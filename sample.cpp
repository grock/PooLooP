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
 * logging.cpp.
 * 
 * Manages a recorded sound sample.
 */

#include "sample.hpp"

int Sample::nameIndex = 0; // Static variable.

/*
 * Default constructor.
 */
Sample::Sample()
{
	playIndex = 0;
	beatCount = 0;
	currentBeat = 1;
	isRecording = false;
}

/*
 * Destructor.
 */
Sample::~Sample()
{
	
}

/*
 * Returns a pointer to the output buffer of the JACK port.
 * return: The pointer to the JACK output buffer.
 */
jack_default_audio_sample_t* Sample::GetOutputBuffer(int playIndex)
{
	return static_cast<jack_default_audio_sample_t*>(jack_port_get_buffer(outputPort, nFramesData[playIndex]));
}

/*
 * Creates a pointer to uninitialized JACK data.
 * This is used to silence JACK ports when playback is paused/stopped.
 * return: The input data. (Which is empty)
 */
std::unique_ptr<jack_default_audio_sample_t[]> Sample::GetEmptyInputData(jack_nframes_t pNFrames)
{
	return std::make_unique<jack_default_audio_sample_t[]>(sizeof(jack_default_audio_sample_t) * pNFrames);
}

/*
 * Returns the name of the sample.
 * return: The name of the sample.
 */
std::string Sample::GetName()
{
	return name;
}

/*
 * Sets the name of the sample.
 * pName: The name to assign to the sample.
 */
void Sample::SetName(std::string pName)
{
	if(pName != "")
	{
		name = pName;
	}
}

/*
 * Returns the beat count of the sample.
 * return: The beat count of the sample.
 */
int Sample::GetBeatCount()
{
	return beatCount;
}

/*
 * Set the beat count of the sample.
 * pBeatCount: The number of beats of the sample.
 */
void Sample::SetBeatCount(int pBeatCount)
{
	if(pBeatCount > 0)
	{
		beatCount = pBeatCount;
	}
}

/*
 * Registers the JACK port from the information already available in the class.
 * This method is useful in the case where the connection to JACK is closed/lost
 * and the previously created ports need to be recreated as they were before
 * in the new connection.
 * pJackClient: The JACK client to which the application is connected.
 * return: True if the port recreation is successful, false otherwise.
 */
bool Sample::ReRegisterJackPort(jack_client_t* pJackClient)
{
	// If no port name has been previously set, it means that no previous
	// connection existed.
	if(name != "")
	{
		return RegisterJackPort(pJackClient, name, true);
	}
	
	return false;
}

/*
 * Creates and registers the JACK port.
 * pJackClient: The JACK client to which the application is connected.
 * pPortName: The name of the port to create.
 * pIsReconnect: Tells if the port is to be already exists and is to be reconnected to.
 * return: True if the port creation is successful, false otherwise.
 */
bool Sample::RegisterJackPort(jack_client_t* pJackClient, std::string pPortName, bool pIsReconnect)
{
	// In the case of a reconnection, no change needs to be done to the name and the name index.
	if(pIsReconnect)
	{
		name = pPortName;
	}
	else
	{
		name = pPortName + "_" + std::to_string(Sample::nameIndex);
		Sample::nameIndex++;
	}
	outputPort = jack_port_register(pJackClient, name.data(), JACK_DEFAULT_AUDIO_TYPE, JackPortIsOutput, 0);
	return outputPort != nullptr;
}

/*
 * Unregisters (delete) the JACK port.
 * Since there is only one port registered in the class, there is
 * no need to receive it as an argument.
 * pJackClient: The JACK client to which the application is connected.
 * pPortName: The name of the port to remove.
 * return: True if the unregistration is successful, false otherwise.
 */
bool Sample::UnregisterJackPort(jack_client_t* pJackClient)
{
	// This function return 0 on success, so the value is reversed to
	// get "true" on success and false on failure.
	return !jack_port_unregister(pJackClient, outputPort);
}

/*
 * Connects the output of the sample to the input received as argument.
 * pJackClient: The JACK client to which the application is connected.
 * pInputPort: The name of the input port to connect to.
 * return: True if the connection is successful or already active, false otherwise.
 */
bool Sample::ConnectOutputToInput(jack_client_t* pJackClient, std::string pClientName, std::string pInputPort)
{
	// The jack_connect function returns 0 on success, EEXIST if the connection already exists
	// or a non-zero value if there is an error.
	// This function will return true both if the connection is successfully made or if it already existed
	// before trying to make the connection, and it will return false in any other case.
	int ret = jack_connect(pJackClient, std::string(pClientName + ":" + name).data(), pInputPort.data());
	return (ret == 0 || ret == EEXIST);
}

/*
 * Tells if the data vector is empty or not.
 * return: True is the data vector is empty, false otherwise.
 */
bool Sample::IsEmpty()
{
	return data.empty();
}

/*
 * Appends sound data to the sound data vector.
 * pData: The sound data received from JACK.
 * pNFramesData: The frame data received from JACK.
 */
void Sample::AppendData(std::shared_ptr<jack_default_audio_sample_t[]> pData, jack_nframes_t pNFramesData)
{
	data.push_back(pData);
	nFramesData.push_back(pNFramesData);
}

/*
 * Returns the JACK input port of the sample.
 * return: JACK input port.
 */
std::shared_ptr<jack_default_audio_sample_t[]> Sample::GetInputData()
{
	return data[playIndex];
}

/*
 * Returns the JACK output port of the sample.
 * return: JACK output port.
 */
jack_port_t* Sample::GetOutputPort()
{
	return outputPort;
}

/*
 * Plays the next piece of sound data.
 * It will play the audio until it reaches the end of its data, then
 * it will do nothing until the method resetPlayIndex is called.
 * pGain: Represent the volume of the output. NOT USED AT THE MOMENT.
 */
void Sample::PlayData(float pGain)
{
	// Don't play any sound while the sample is recording.
	if(isRecording)
	{
		return;
	}
	
	if(!data.empty())
	{
		if(playIndex < data.size())
		{
			std::memcpy(GetOutputBuffer(playIndex), data[playIndex].get(), sizeof(jack_default_audio_sample_t) * nFramesData[playIndex]); // Original line without gain modification.
			
			// Todo: All it actually does it to add some white noise, and it also starts as soon as the 4th beat starts, which is too soon.
			// Multiply the sound value pointed by the pointer by the gain value.
			/*
			*data[playIndex].get() = *data[playIndex].get() * pGain;
			
			std::memcpy(GetOutputBuffer(playIndex), data[playIndex].get(), sizeof(jack_default_audio_sample_t) * nFramesData[playIndex]);
			*/
			playIndex++;
		}
		else
		{
			// In the case where the play index goes beyond the length of the vector, clear the audio.
			ClearSound();
		}
	}
}

/*
 * Copy empty data into the JACK output port.
 * It is necessary to clear the data in the output port because otherwise
 * the last sound data that was copied to it will be played in loop.
 * This means that when the playback is paused/stopped, a steady sound will
 * still be heard from the output port, and this is not desired.
 * Copying empty data in the port will silence it.
 */
void Sample::ClearSound()
{
	if(!data.empty())
	{
		std::memcpy(GetOutputBuffer(nFramesData[0]), GetEmptyInputData(nFramesData[0]).get(), sizeof(jack_default_audio_sample_t) * nFramesData[0]);
	}
}

/*
 * Sets the play index back to 0 and the current beat to 1.
 */
void Sample::ResetPlayIndex()
{
	playIndex = 0;
	currentBeat = 1;
	ClearSound();
}

/*
 * Increments the current beat variable to keep track of the playback.
 */
void Sample::IncrementCurrentBeat()
{
	currentBeat++;
}

/*
 * Tells if the sample is ready to reset to its beginning.
 * return: True if the current beat is the same as the beat count, false otherwise.
 */
bool Sample::IsReadyToReset()
{
	return currentBeat == beatCount;
}

/*
 * Gets the state of the recording variable.
 * return: True if the sample is currently recording audio, false otherwise.
 */
bool Sample::GetIsRecording()
{
	return isRecording;
}

/*
 * Sets the state of the recording variable.
 * pIsRecording: True if the sample is currently in record mode, false otherwise.
 */
void Sample::SetIsRecording(bool pIsRecording)
{
	isRecording = pIsRecording;
}
