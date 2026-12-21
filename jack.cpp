/*
	PooLooP, an application that loops and records in real-time.
	Copyright (C) 2026 The KrocK

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

/*
 * KrocK - 2026-03-01
 * 
 * jack.cpp.
 * 
 * Manages everything related to JACK.
 */

#include "jack.hpp"

// These are all static variables.
jack_port_t *Jack::inputPort = nullptr;
jack_port_t *Jack::outputPort = nullptr;
jack_client_t *Jack::client = nullptr;
const char *Jack::client_name = "PooLooP";
const char *Jack::server_name = nullptr;
jack_options_t Jack::options = JackNullOption;
jack_status_t Jack::status;
bool Jack::isJackConnected = false;
float Jack::delta = 0.0;
int Jack::recordedBeats = 0;
wxStopWatch Jack::loopTimer;
float Jack::gain = 1.0;

/*
 * Default constructor.
 */
Jack::Jack()
{
	
}

/*
 * Destructor.
 */
Jack::~Jack()
{
	
}

/*
 * This callback function is run by JACK to process the audio.
 * Plays the audio received from the input and recorded samples if playback is active.
 * Manages the tempo and metronome.
 * Records the audio received if recording is active
 * nframes: The number of sound frames to process.
 * arg: Some thread info it seems, I'm not sure what it is used for, and I'm not sure if I need it.
 * return: Success.
 */
int Jack::Process(jack_nframes_t nframes, void *arg)
{
	jack_default_audio_sample_t *in = nullptr;
	jack_default_audio_sample_t *out = nullptr;
	
	in = static_cast<jack_default_audio_sample_t*>(jack_port_get_buffer(Jack::inputPort, nframes));
	out = static_cast<jack_default_audio_sample_t*>(jack_port_get_buffer(Jack::outputPort, nframes));
	
	// When the playback is running, the recorded sounds are sent to the JACK output port.
	if(GlobalVariables::isRunning)
	{
		if(!GlobalVariables::samples.empty())
		{
			for(int i = 0; i < GlobalVariables::samples.size(); i++)
			{
				if(!GlobalVariables::samples[i].IsEmpty())
				{
					GlobalVariables::samples[i].PlayData(Jack::gain);
				}
			}
		}
		
		std::memcpy(out, in, sizeof(jack_default_audio_sample_t) * nframes);
	}
	else
	{
		std::memcpy(out, Sample::GetEmptyInputData(nframes).get(), sizeof(jack_default_audio_sample_t) * nframes);
		
		if(!GlobalVariables::samples.empty())
		{
			for(int i = 0; i < GlobalVariables::samples.size(); i++)
			{
				if(!GlobalVariables::samples[i].IsEmpty())
				{
					GlobalVariables::samples[i].ClearSound();
				}
			}
		}
	}
	
	// When the record is running, the sounds from the JACK input port are saved to a sound buffer.
	// If the recording has been stopped in-between this execution and the previous one, the audio frames also need to be saved to the current sample.
	// The "isStopRecording" variable is there to detect when this happens.
	if(GlobalVariables::isRecording || GlobalVariables::isStopRecording)
	{
		GlobalVariables::isStopRecording = false;
		// I believe that the pointer created here should be a shared_ptr, since it will be passed to the Sample class, which uses shared pointers.
		// But for some reason, I can't get the following line to compile when using make_shared, and the same code compiles when using make_unique.
		std::unique_ptr<jack_default_audio_sample_t[]> sampleData = std::make_unique<jack_default_audio_sample_t[]>(sizeof(jack_default_audio_sample_t) * nframes);
		std::memcpy(sampleData.get(), in, sizeof(jack_default_audio_sample_t) * nframes);
		GlobalVariables::samples[GlobalVariables::sampleIndex - 1].AppendData(std::move(sampleData), nframes);
	}
	
	Jack::delta = Jack::loopTimer.Time() / 1000.0; // Returns milliseconds, so we divide by 1000.0 to get seconds.
	Jack::loopTimer.Start(0);
	GlobalVariables::beatTime += delta;
	
	if(GlobalVariables::isRunning)
	{
		if(GlobalVariables::beatTime >= GlobalVariables::beatLength)
		{
			GlobalVariables::beatTime = 0.0;
			Jack::gain = 1.0; // Set the gain back to 100%.
			
			// Reset the beat progress on the UI.
			wxCommandEvent event(wxEVT_BEAT_PROGRESS_RESETED, wxControlIDs::ID_Window);
			wxPostEvent(wxApp::GetMainTopWindow(), event);
			
			if(GlobalVariables::isRecording)
			{
				Jack::recordedBeats++;
				if(Jack::recordedBeats >= GlobalVariables::beatsToRecord)
				{
					Jack::recordedBeats = 0;
					// This is not done like in the documentation since the documentation assumes
					// that the event would be called from inside a wxWidgets object.
					// The following lines have been made up by mixing some pieces of code found
					// the wxWidgets forum and Stack Overflow.
					wxCommandEvent event(wxEVT_RECORDING_ENDED, wxControlIDs::ID_Window);
					wxPostEvent(wxApp::GetMainTopWindow(), event);
				}
			}
			
			if(GlobalVariables::currentBeat == GlobalVariables::beats)
			{
				// If the beat is 1 and recording is waiting to start, start recording.
				GlobalVariables::currentBeat = 1;
				if(GlobalVariables::isStartRecording)
				{
					GlobalVariables::isStartRecording = false;
					GlobalVariables::isRecording = true;
					Logging::PrintLogMessage("Recording started.", LogMessageType::Record);
					
					GlobalVariables::samples[GlobalVariables::sampleIndex - 1].SetIsRecording(true);
					GlobalVariables::samples[GlobalVariables::sampleIndex - 1].SetBeatCount(GlobalVariables::beatsToRecord);
					//std::cout << "beatstorecord:" << GlobalVariables::beatsToRecord << "beatcount:" << GlobalVariables::samples[GlobalVariables::sampleIndex - 1].getBeatCount() << std::endl;
					GlobalVariables::samples[GlobalVariables::sampleIndex - 1].ResetPlayIndex();
					
					// When the record is running, the sounds from the JACK input port are saved to a sound buffer.
					// I believe that the pointer created here should be a shared_ptr, since it will be passed to the Sample class, which uses shared pointers.
					// But for some reason, I can't get the following line to compile when using make_shared, and the same code compiles when using make_unique.
					std::unique_ptr<jack_default_audio_sample_t[]> sampleData = std::make_unique<jack_default_audio_sample_t[]>(sizeof(jack_default_audio_sample_t) * nframes);
					std::memcpy(sampleData.get(), in, sizeof(jack_default_audio_sample_t) * nframes);
					GlobalVariables::samples[GlobalVariables::sampleIndex - 1].AppendData(std::move(sampleData), nframes);
					
					wxCommandEvent event(wxEVT_RECORDING_STARTED, wxControlIDs::ID_Window);
					wxPostEvent(wxApp::GetMainTopWindow(), event);
				}
			}
			else
			{
				GlobalVariables::currentBeat++;
			}
		}
		else
		{
			// Update the beat progress on the UI.
			wxCommandEvent event(wxEVT_BEAT_PROGRESSED, wxControlIDs::ID_Window);
			wxPostEvent(wxApp::GetMainTopWindow(), event);
		}
	}
	else
	{
		// When the playback is not running, we reset all value timing values.
		Jack::delta = 0.0;
	}
	
	// Todo: This doesn't work, either fit it or remove it.
	// If after the processing, we are now at the last beat before resetting, we check to lower the gain just before the loop.
	// This is done in order to prevent from hearing sound artifacts from the sudden change between the last sample played and the first.
	// *** Note ***
	// *** Beats are never actually of the same exact length, so the gain lowering must start early enough to be effective in the case
	// *** where a beat is shorter, but also long enough to have the desired effect.
	/*if(GlobalVariables::currentBeat == GlobalVariables::beats)
	{
		// Start lowering the gain at 20 milliseconds before the end of the beat.
		if(GlobalVariables::beatLength - GlobalVariables::beatTime <= GAIN_DROP_DURATION)
		{
			Jack::gain = Jack::gain - GAIN_DROP;
			Logging::PrintLogMessage("Volume reduced 10%.", LogMessageType::Debug);
			Logging::PrintLogMessage(Jack::gain, LogMessageType::Debug);
		}
	}*/
	
	return 0;
}

/*
 * When the server is closed or kicks the client out.
 * arg: I don't know.
 */
void Jack::JackShutdown(void *arg)
{
	isJackConnected = false;
	wxCommandEvent event(wxEVT_JACK_CONNECTION_LOST, wxControlIDs::ID_Window);
	wxPostEvent(wxApp::GetMainTopWindow(), event);
	Logging::PrintLogMessage(std::string("The connection to JACK has been closed."), LogMessageType::Warning);
}

/*
 * Connects the client to the JACK server.
 * return: True if the connection is opened successfully, false otherwise.
 */
bool Jack::InitializeJack()
{
	bool isSuccess = true;
	
	// Open a client connection to the JACK server.
	Jack::client = jack_client_open(Jack::client_name, Jack::options, &Jack::status, Jack::server_name);
	if(client == nullptr)
	{
		Logging::PrintLogMessage("jack_client_open() failed.", LogMessageType::Error);
		Logging::PrintLogMessage("	Status code: " + Jack::status, LogMessageType::Error);
		if(Jack::status & JackServerFailed)
		{
			Logging::PrintLogMessage("Unable to connect to JACK.", LogMessageType::Error);
		}
		isSuccess = false;
	}
	
	if(Jack::status & JackServerStarted)
	{
		Jack::client_name = jack_get_client_name(Jack::client);
		Logging::PrintLogMessage("JACK started", LogMessageType::Information);
	}
	
	if(Jack::status & JackNameNotUnique)
	{
		client_name = jack_get_client_name(Jack::client);
		Logging::PrintLogMessage("Unique name " + std::string(Jack::client_name) + " assigned.", LogMessageType::Error);
	}
	
	// Tell JACK to call "process" when there is work to do.
	jack_set_process_callback(Jack::client, Jack::Process, 0);
	
	// Tell JACK to call "jack_shutdown" if the server is closed, or kicks the application out.
	jack_on_shutdown(Jack::client, Jack::JackShutdown, 0);
	
	// Display the current sample rate.
	Logging::PrintLogMessage("Engine sample rate: " + std::to_string(jack_get_sample_rate(Jack::client)) + ".", LogMessageType::Information);
	
	// Create ports.
	Jack::inputPort = jack_port_register(Jack::client, "input", JACK_DEFAULT_AUDIO_TYPE, JackPortIsInput, 0);
	Jack::outputPort = jack_port_register(Jack::client, "output", JACK_DEFAULT_AUDIO_TYPE, JackPortIsOutput, 0);
	
	if((Jack::inputPort == nullptr) || (Jack::outputPort == nullptr))
	{
		Logging::PrintLogMessage("No more JACK ports available.", LogMessageType::Error);
		isSuccess = false;
	}
	
	// Tell JACK that the client is ready. The "process" callback will start running.
	if(jack_activate(Jack::client)) 
	{
		Logging::PrintLogMessage("Cannot activate client.", LogMessageType::Error);
		isSuccess = false;
	}
	
	delta = 0;
	Jack::isJackConnected = isSuccess;
	return isSuccess;
}

/*
 * Disconnects the client from the JACK server.
 * return: True if the connection is successfully closed, false otherwise.
 */
bool Jack::CloseJack()
{
	bool isSuccess = true;
	
	if(Jack::isJackConnected)
	{
		if(jack_client_close(Jack::client))
		{
			// I have no idea how this can happen, but I keep the code nonetheless.
			Logging::PrintLogMessage("Cannot close the JACK client.", LogMessageType::Error);
			isSuccess = false;
		}
		else
		{
			Logging::PrintLogMessage("Client connection to JACK closed.", LogMessageType::Information);
		}
	}
	
	Jack::isJackConnected = !isSuccess;
	return isSuccess;
}

/*
 * Returns the pointer to the Jack client.
 * return: The pointer to the Jack client.
 */
jack_client_t *Jack::GetClient()
{
	return Jack::client;
}

/*
 * Returns the name of the Jack client.
 * return: The name of the Jack client.
 */
const char *Jack::GetClientName()
{
	return Jack::client_name;
}

/*
 * Returns the state of the connection to the Jack client.
 * return: true if the Jack client is connected, false otherwise.
 */
bool Jack::IsJackConnected()
{
	return Jack::isJackConnected;
}

/*
 * Returns the number of connections from the output port of the application
 * to other input ports.
 * return: The number of output connections to other input ports.
 */
int Jack::HasOutputConnections()
{
	return jack_port_connected(Jack::outputPort);
}

/*
 * Returns the names of the input ports that are connected to the output
 * port of the application.
 * return: The connections of the output port.
 */
const char **Jack::GetConnections()
{
	return jack_port_get_connections(outputPort);
}

/*
 * Frees the pointers returned by the GetConnections function.
 */
void Jack::FreeInputPorts(const char **pInputPorts)
{
	jack_free(pInputPorts);
}
