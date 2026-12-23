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
 * KrocK - 2025-04-28.
 * PooLooP.
 * An application that loops and records in real-time.
 * 
 * It allows a musician to play and record looping samples and improvise
 * music on their instrument at the same time.
 * The application is nothing revolutionary, but it provides a sample and clear
 * way to work with loops, which isn't the case with other loop programs
 * that I have come to try.
 */

/***********************************************************************
 *** Todo
 **********************************************************************/

/***********************************************************************
 *** Bugs
 **********************************************************************/

/***********************************************************************
 *** Tests
 **********************************************************************/

/***********************************************************************
 *** Basic C/C++ includes.
 **********************************************************************/
#include <cstring>
#include <string>
#include <vector>
#include <memory>
#include <fstream>

/***********************************************************************
 *** wxWidgets includes.
 **********************************************************************/
#include <wx/wx.h>
#include <wx/spinctrl.h>
#include <wx/listctrl.h>
#include <wx/sound.h>
#include <wx/imagpng.h>
#include <wx/stdpaths.h>

/***********************************************************************
 *** Local includes.
 **********************************************************************/
#include "global.hpp"
#include "logging.hpp"
#include "sample.hpp"
#include "jack.hpp"

// Resources
#include "Hack-Bold.h"
#include "Hack-BoldItalic.h"
#include "Hack-Italic.h"
#include "Hack-Regular.h"
#include "click.h"
#include "metronome_click_signal.h"
#include "pooloop_logo.h"
#include "record_signal.h"

/***********************************************************************
 *** Global constants.
 **********************************************************************/
// Beats and tempo.
const double SECONDS_IN_A_MINUTE = 60.0;
const int DEFAULT_BEAT_COUNT = 4;
const int DEFAULT_TEMPO = 120;
const int DEFAULT_BEATS_TO_RECORD = 4;
const double METRONOME_CLICK_SIGNAL_LENGTH = 0.2;

/*
 * The class for the wxWidgets window frame.
 */
class MyFrame : public wxFrame
{
	private:
		// Primary events.
		void OnConnectJack(wxCommandEvent& pEvent);
		void OnDisconnectJack(wxCommandEvent& pEvent);
		void OnExit(wxCommandEvent& pEvent);
		void OnAbout(wxCommandEvent& pEvent);
		void OnClose(wxCloseEvent& pEvent);
		
		// User action events.
		void OnPlay(wxCommandEvent& pEvent);
		void OnRecord(wxCommandEvent& pEvent);
		void OnDeleteSample(wxCommandEvent& pEvent);
		void OnDeleteAllSamples(wxCommandEvent& pEvent);
		void OnMetronome(wxCommandEvent& pEvent);
		void OnTempo(wxCommandEvent& pEvent);
		void OnBeatCountChanged(wxCommandEvent& pEvent);
		void OnBeatsToRecordChanged(wxCommandEvent& pEvent);
		
		// Recurring events.
		void OnRecordingStarted(wxCommandEvent& pEvent);
		void OnRecordingEnded(wxCommandEvent& pEvent);
		void OnBeatProgressReseted(wxCommandEvent& pEvent);
		void OnBeatProgressed(wxCommandEvent& pEvent);
		void OnLogMessageSent(wxCommandEvent& pEvent);
		
		// Other events.
		void OnJackConnectionLost(wxCommandEvent& pEvent);
		
		// Standard methods.
		float CalculateBeatLength(const int pTempo);
		void Initialize();
		void InitializeSamples();
		void StartPlayback();
		void StopPlayback();
		void StartRecording();
		void StopRecording();
		void UpdateBeatSignals();
		void LockUIPlay();
		void UnlockUIPlay();
		void LockUIRecord();
		void UnlockUIRecord();
		void LockUIJackNotConnected();
		void UnlockUIJackConnected();
		void ToggleJackConnectDisconnectMenuItem(const bool pIsConnect);
		void ShowHideMetronomeClickSignal(const bool isShown);
		void ShowHideRecordSignal(const bool isShown);
		std::string GetFontDataAsFilePath();
		
		// GUI controls
		wxMenu *menuFile = nullptr;
		wxMenu *menuHelp = nullptr;
		wxMenuBar *menuBar = nullptr;
		wxBoxSizer *vBoxSizerMain = nullptr;
		wxBoxSizer *hBoxSizerControls = nullptr;
		wxBoxSizer *vBoxSizerPlay = nullptr;
		wxBoxSizer *vBoxSizerSamples = nullptr;
		wxBoxSizer *vBoxSizerRecord = nullptr;
		wxButton *buttonPlay = nullptr;
		wxStaticText *staticTextBeatCountLabel = nullptr;
		wxSpinCtrl *spinCtrlBeatCount = nullptr;
		wxStaticText *staticTextTempoLabel = nullptr;
		wxSpinCtrl *spinCtrlTempo = nullptr;
		wxCheckBox *buttonMetronome = nullptr;
		wxGauge *gaugeBeatProgress = nullptr;
		wxStaticText *staticTextBeatCountNumber = nullptr;
		wxListBox *listBoxSamples = nullptr;
		wxButton *buttonDeleteSample = nullptr;
		wxButton *buttonDeleteAllSamples = nullptr;
		wxButton *buttonRecord = nullptr;
		wxStaticText *staticTextBeatToRecordLabel = nullptr;
		wxSpinCtrl *spinCtrlBeatsToRecord = nullptr;
		wxStaticText *staticTextSampleNameLabel = nullptr;
		wxTextCtrl *textCtrlSampleName = nullptr;
		wxTextCtrl *textCtrlLog = nullptr;
		wxSound *soundMetronomeClick = nullptr;
		wxStaticBitmap *bitmapLogo = nullptr;
		wxStaticBitmap *bitmapMetronomeClickSignal = nullptr;
		wxStaticBitmap *bitmapRecordSignal = nullptr;
		
		// Variables.
		bool isMetronomeActive = false;
	
	protected:
	
	public:
		MyFrame();
};

/*
 * The class for the wxWidgets application.
 */
class MyApp : public wxApp
{
	public:
		bool OnInit() override;
};

/*
 * Initialization of the wxWidgets window frame.
 * return: Success.
 */
bool MyApp::OnInit()
{
	MyFrame *frame = new MyFrame(); // This pointer is deleted automatically by wxWidgets.
	frame->Show(true);
	return true;
}

// This is the "main" function.
wxIMPLEMENT_APP(MyApp);

/*
 * Definition of the wxWidgets window frame.
 */
MyFrame::MyFrame() : wxFrame(nullptr, wxID_ANY, APPLICATION_NAME)
{
	// Every pointer instanciated here will be automatically deleted once the window is destroyed.
	
	// For conversion of PNG images to resource.
	wxImage::AddHandler(new wxPNGHandler);
	
	// Font.
	//wxFont::AddPrivateFont(FONT_PATH);
	//wxWindow::SetFont(wxFont(wxFontInfo(12).FaceName("Hack").Bold()));
	std::string fontPath = GetFontDataAsFilePath();
	if(fontPath != "")
	{
		wxFont::AddPrivateFont(fontPath);
		wxWindow::SetFont(wxFont(wxFontInfo(12).FaceName("Hack").Bold()));
	}
	
	// Menu and status bar controls.
	menuFile = new wxMenu;
	menuFile->Append(ID_Connect_Jack, "&Connect to JACK\tCtrl+J", "Connects the application to JACK.");
	menuFile->Append(ID_Disconnect_Jack, "&Disconnect from JACK\tCtrl+K", "Disconnects the application from JACK.");
	menuFile->AppendSeparator();
	menuFile->Append(wxID_EXIT);
	
	menuHelp = new wxMenu;
	menuHelp->Append(wxID_ABOUT);
	
	menuBar = new wxMenuBar;
	menuBar->Append(menuFile, "&File");
	menuBar->Append(menuHelp, "&Help");
	
	SetMenuBar(menuBar);
	
	CreateStatusBar();
	SetStatusText("Not connected to JACK.");
	
	// Containers.
	vBoxSizerMain = new wxBoxSizer(wxVERTICAL);
	hBoxSizerControls = new wxBoxSizer(wxHORIZONTAL);
	vBoxSizerPlay = new wxBoxSizer(wxVERTICAL);
	vBoxSizerPlay->SetMinSize(200, 0);
	vBoxSizerSamples = new wxBoxSizer(wxVERTICAL);
	vBoxSizerRecord = new wxBoxSizer(wxVERTICAL);
	vBoxSizerRecord->SetMinSize(200, 0);
	vBoxSizerMain->Add(hBoxSizerControls, wxSizerFlags(1).Expand());
	hBoxSizerControls->Add(vBoxSizerPlay);
	hBoxSizerControls->Add(vBoxSizerSamples, wxSizerFlags(1).Expand());
	hBoxSizerControls->Add(vBoxSizerRecord);
	
	// Playback controls.
	buttonPlay = new wxButton(this, wxControlIDs::ID_Play, "Play");
	vBoxSizerPlay->Add(buttonPlay, wxSizerFlags(0).Expand());
	vBoxSizerPlay->AddSpacer(10);
	staticTextBeatCountLabel = new wxStaticText(this, wxControlIDs::ID_Beat_Count_Label, "Beats Per Measure", wxDefaultPosition, wxDefaultSize, 0, wxStaticTextNameStr);
	vBoxSizerPlay->Add(staticTextBeatCountLabel, wxSizerFlags(0).Align(wxALIGN_CENTER_HORIZONTAL));
	spinCtrlBeatCount = new wxSpinCtrl(this, wxControlIDs::ID_Beat_Count, "Beats", wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS | wxALIGN_CENTRE_HORIZONTAL, 1, 16, 4);
	spinCtrlBeatCount->SetValue(DEFAULT_BEAT_COUNT);
	vBoxSizerPlay->Add(spinCtrlBeatCount, wxSizerFlags(0).Expand());
	vBoxSizerPlay->AddSpacer(10);
	staticTextTempoLabel = new wxStaticText(this, wxControlIDs::ID_Tempo_Label, "Tempo", wxDefaultPosition, wxDefaultSize, 0, wxStaticTextNameStr);
	vBoxSizerPlay->Add(staticTextTempoLabel, wxSizerFlags(0).Align(wxALIGN_CENTER_HORIZONTAL));
	spinCtrlTempo = new wxSpinCtrl(this, wxControlIDs::ID_Tempo, "Tempo", wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS | wxALIGN_CENTRE_HORIZONTAL, 30, 200, 120);
	spinCtrlTempo->SetValue(DEFAULT_TEMPO);
	vBoxSizerPlay->Add(spinCtrlTempo, wxSizerFlags(0).Expand());
	vBoxSizerPlay->AddSpacer(10);
	buttonMetronome = new wxCheckBox(this, wxControlIDs::ID_Metronome, "Metronome");
	vBoxSizerPlay->Add(buttonMetronome, wxSizerFlags(0).Expand());
	staticTextBeatCountNumber = new wxStaticText(this, wxControlIDs::ID_Beat_Counter_Number, "1", wxDefaultPosition, wxDefaultSize, 0, wxStaticTextNameStr);
	staticTextBeatCountNumber->SetOwnFont(wxFont(wxFontInfo(60).FaceName("Hack").Bold()));
	vBoxSizerPlay->Add(staticTextBeatCountNumber, wxSizerFlags(0).Align(wxALIGN_CENTER_HORIZONTAL));
	gaugeBeatProgress = new wxGauge(this, wxControlIDs::ID_Beat_Progress, 100);
	vBoxSizerPlay->Add(gaugeBeatProgress, wxSizerFlags(0).Expand());
	//wxBitmap clickImage(METRONOME_CLICK_SIGNAL_PATH, wxBITMAP_TYPE_PNG);
	//bitmapMetronomeClickSignal = new wxStaticBitmap(this, wxControlIDs::ID_Metronome_Click_Signal, clickImage);
	wxBitmap clickImage = wxBitmap::NewFromPNGData(assets_metronome_click_signal_png, assets_metronome_click_signal_png_len);
	bitmapMetronomeClickSignal = new wxStaticBitmap(this, wxControlIDs::ID_Metronome_Click_Signal, clickImage);
	vBoxSizerPlay->Add(bitmapMetronomeClickSignal, wxSizerFlags(1).Align(wxALIGN_CENTER_HORIZONTAL));
	
	// Sample controls.
	listBoxSamples = new wxListBox(this, wxControlIDs::ID_Sample_List, wxDefaultPosition, wxDefaultSize, 0, nullptr, wxLB_SINGLE, wxDefaultValidator, wxListBoxNameStr);
	vBoxSizerSamples->Add(listBoxSamples, wxSizerFlags(1).Expand());
	
	// Recording controls.
	buttonRecord = new wxButton(this, wxControlIDs::ID_Record, "Record");
	vBoxSizerRecord->Add(buttonRecord, wxSizerFlags(0).Expand());
	vBoxSizerRecord->AddSpacer(10);
	staticTextBeatToRecordLabel = new wxStaticText(this, wxControlIDs::ID_Beats_To_Record_Label, "Beats To Record", wxDefaultPosition, wxDefaultSize, 0, wxStaticTextNameStr);
	vBoxSizerRecord->Add(staticTextBeatToRecordLabel, wxSizerFlags(0).Align(wxALIGN_CENTER_HORIZONTAL));
	spinCtrlBeatsToRecord = new wxSpinCtrl(this, wxControlIDs::ID_Beats_To_Record, "Beats to record", wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS | wxALIGN_CENTRE_HORIZONTAL, 1, 16, 4);
	spinCtrlBeatsToRecord->SetValue(DEFAULT_BEATS_TO_RECORD);
	vBoxSizerRecord->Add(spinCtrlBeatsToRecord, wxSizerFlags(0).Expand());
	vBoxSizerRecord->AddSpacer(10);
	staticTextSampleNameLabel = new wxStaticText(this, wxControlIDs::ID_Sample_Name_Label, "Sample Name", wxDefaultPosition, wxDefaultSize, 0, wxStaticTextNameStr);
	vBoxSizerRecord->Add(staticTextSampleNameLabel, wxSizerFlags(0).Align(wxALIGN_CENTER_HORIZONTAL));
	textCtrlSampleName = new wxTextCtrl(this, wxControlIDs::ID_Sample_Name, "Sample");
	vBoxSizerRecord->Add(textCtrlSampleName, wxSizerFlags(0).Expand());
	vBoxSizerRecord->AddSpacer(10);
	buttonDeleteSample = new wxButton(this, wxControlIDs::ID_Delete_Sample, "Delete sample");
	vBoxSizerRecord->Add(buttonDeleteSample, wxSizerFlags(0).Expand());
	//wxBitmap image(LOGO_PATH, wxBITMAP_TYPE_PNG);
	//bitmapLogo = new wxStaticBitmap(this, wxControlIDs::ID_Logo, image);
	wxBitmap image = wxBitmap::NewFromPNGData(assets_pooloop_logo_png, assets_pooloop_logo_png_len);
	bitmapLogo = new wxStaticBitmap(this, wxControlIDs::ID_Logo, image);
	vBoxSizerRecord->Add(bitmapLogo, wxSizerFlags(1).Align(wxALIGN_CENTER_HORIZONTAL));
	buttonDeleteAllSamples = new wxButton(this, wxControlIDs::ID_Delete_All_Samples, "Delete All Samples");
	vBoxSizerRecord->Add(buttonDeleteAllSamples, wxSizerFlags(0).Expand());
	
	// Logging controls.
	textCtrlLog = new wxTextCtrl(this, ID_Log, "", wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE | wxTE_READONLY);
	vBoxSizerMain->Add(textCtrlLog, wxSizerFlags(1).Expand());
	
	// Metronome click sound.
	// This sound is played by wxWidgets and doesn't interact with JACK directly.
	//soundMetronomeClick = new wxSound(METRONOME_CLICK_SOUND_PATH, false);
	soundMetronomeClick = new wxSound(assets_click_wav_len, assets_click_wav);
	if(soundMetronomeClick->IsOk())
	{
		Logging::PrintLogMessage("The metronome click sound file has been successfully loaded.", LogMessageType::Information);
	}
	else
	{
		Logging::PrintLogMessage("The metronome click sound file could not be loaded.", LogMessageType::Information);
	}
	
	SetSizerAndFit(vBoxSizerMain);
	
	// Events
	Bind(wxEVT_BUTTON, &MyFrame::OnPlay, this, wxControlIDs::ID_Play);
	Bind(wxEVT_BUTTON, &MyFrame::OnRecord, this, wxControlIDs::ID_Record);
	Bind(wxEVT_BUTTON, &MyFrame::OnDeleteSample, this, wxControlIDs::ID_Delete_Sample);
	Bind(wxEVT_BUTTON, &MyFrame::OnDeleteAllSamples, this, wxControlIDs::ID_Delete_All_Samples);
	Bind(wxEVT_CHECKBOX, &MyFrame::OnMetronome, this, wxControlIDs::ID_Metronome);
	Bind(wxEVT_SPINCTRL, &MyFrame::OnTempo, this, wxControlIDs::ID_Tempo);
	Bind(wxEVT_SPINCTRL, &MyFrame::OnBeatCountChanged, this, wxControlIDs::ID_Beat_Count);
	Bind(wxEVT_SPINCTRL, &MyFrame::OnBeatsToRecordChanged, this, wxControlIDs::ID_Beats_To_Record);
	
	Bind(wxEVT_MENU, &MyFrame::OnConnectJack, this, wxControlIDs::ID_Connect_Jack);
	Bind(wxEVT_MENU, &MyFrame::OnDisconnectJack, this, wxControlIDs::ID_Disconnect_Jack);
	Bind(wxEVT_MENU, &MyFrame::OnAbout, this, wxID_ABOUT);
	Bind(wxEVT_MENU, &MyFrame::OnExit, this, wxID_EXIT);
	Bind(wxEVT_CLOSE_WINDOW, &MyFrame::OnClose, this); // Don't set any ID as the 4th argument or the method will never be called.
	
	Bind(wxEVT_RECORDING_STARTED, &MyFrame::OnRecordingStarted, this, wxControlIDs::ID_Window);
	Bind(wxEVT_RECORDING_ENDED, &MyFrame::OnRecordingEnded, this, wxControlIDs::ID_Window);
	Bind(wxEVT_BEAT_PROGRESS_RESETED, &MyFrame::OnBeatProgressReseted, this, wxControlIDs::ID_Window);
	Bind(wxEVT_BEAT_PROGRESSED, &MyFrame::OnBeatProgressed, this, wxControlIDs::ID_Window);
	Bind(wxEVT_LOG_MESSAGE_SENT, &MyFrame::OnLogMessageSent, this, wxControlIDs::ID_Window);
	
	Bind(wxEVT_JACK_CONNECTION_LOST, &MyFrame::OnJackConnectionLost, this, wxControlIDs::ID_Window);
	
	SetMinSize(wxSize(WINDOW_WIDTH, WINDOW_HEIGHT));
	
	Initialize();
}

/*
 * When the connect to JACK menu item is pressed.
 * Connect to the JACK server.
 * pEvent: The event that called the method.
 */
void MyFrame::OnConnectJack(wxCommandEvent& pEvent)
{
	if(Jack::InitializeJack())
	{
		// If there are already existing samples in the sample vector,
		// it means that the connection was closed or lost, and then connected
		// again, so the existing ports will be recreated as they were.
		if(!GlobalVariables::samples.empty())
		{
			for(int i = 0; i < GlobalVariables::samples.size(); i++)
			{
				GlobalVariables::samples[i].ReRegisterJackPort(Jack::GetClient());
			}
		}
		
		SetStatusText("Connected to JACK.");
		UnlockUIJackConnected();
		ToggleJackConnectDisconnectMenuItem(!Jack::IsJackConnected());
	}
}

/*
 * When the disconnect from JACK menu item is pressed.
 * Disconnect from the JACK server.
 * pEvent: The event that called the method.
 */
void MyFrame::OnDisconnectJack(wxCommandEvent& pEvent)
{
	if(Jack::CloseJack())
	{
		SetStatusText("Not connected to JACK.");
		LockUIJackNotConnected();
		ToggleJackConnectDisconnectMenuItem(!Jack::IsJackConnected());
	}
}

/*
 * When the application is closed.
 * Disconnect from the JACK server and close the window.
 * pEvent: The event that called the method.
 */
void MyFrame::OnExit(wxCommandEvent& pEvent)
{
	if(Jack::IsJackConnected())
	{
		Jack::CloseJack();
	}
	
	Close(true);
}

/*
 * When the about menu item is pressed.
 * Show an informative message box.
 * pEvent: The event that called the method.
 */
void MyFrame::OnAbout(wxCommandEvent& pEvent)
{
	wxMessageBox("PooLooP v" + APPLICATION_VERSION + "\nA loop application that connects to JACK.", "About PooLooP", wxOK | wxICON_INFORMATION);
}

/*
 * When the window is closed.
 * Disconnect from the JACK server and destroy the window.
 * pEvent: The event that called the method.
 */
void MyFrame::OnClose(wxCloseEvent& pEvent)
{
	if(Jack::IsJackConnected())
	{
		Jack::CloseJack();
	}
	
	Destroy();
}

/*
 * When the recording starts.
 * Change the beat number color to red.
 * pEvent: The event that called the method.
 */
void MyFrame::OnRecordingStarted(wxCommandEvent& pEvent)
{
	staticTextBeatCountNumber->SetOwnForegroundColour(*wxRED);
}

/*
 * When the recording ends.
 * Stop the recording process and switch the beat number color to white.
 * pEvent: The event that called the method.
 */
void MyFrame::OnRecordingEnded(wxCommandEvent& pEvent)
{
	staticTextBeatCountNumber->SetOwnForegroundColour(*wxWHITE);
	StopRecording();
}

/*
 * When the beat progress is reseted.
 * Play the metronome click sound.
 * pEvent: The event that called the method.
 */
void MyFrame::OnBeatProgressReseted(wxCommandEvent& pEvent)
{
	UpdateBeatSignals();
	
	// Reset the samples that are ready to be reseted.
	for(int i = 0; i < GlobalVariables::samples.size(); i++)
	{
		if(GlobalVariables::samples[i].GetIsRecording())
		{
			continue;
		}
		
		if(GlobalVariables::samples[i].IsReadyToReset())
		{
			GlobalVariables::samples[i].ResetPlayIndex();
		}
		else
		{
			GlobalVariables::samples[i].IncrementCurrentBeat();
		}
	}
}

/*
 * When the beat has progressed.
 * Update the progress bar of the current beat.
 * pEvent: The event that called the method.
 */
void MyFrame::OnBeatProgressed(wxCommandEvent& pEvent)
{
	gaugeBeatProgress->SetValue(GlobalVariables::beatTime * 100 / GlobalVariables::beatLength);
	// Hide the metronome click signal after a certain length of time.
	if(GlobalVariables::beatTime >= METRONOME_CLICK_SIGNAL_LENGTH)
	{
		ShowHideMetronomeClickSignal(false);
	}
}

/*
 * When a log message is sent.
 * Write it in the text control of the window.
 * pEvent: The event that called the method.
 */
void MyFrame::OnLogMessageSent(wxCommandEvent& pEvent)
{
	textCtrlLog->AppendText(pEvent.GetString());
	textCtrlLog->AppendText('\n');
}

/*
 * When the connection to JACK is lost.
 * Call the same actions as if it was purposefully disconnected.
 * pEvent: The event that called the method.
 */
void MyFrame::OnJackConnectionLost(wxCommandEvent& pEvent)
{
	if(GlobalVariables::isRunning)
	{
		StopPlayback();
	}
	if(GlobalVariables::isRecording)
	{
		StopRecording();
	}
	
	SetStatusText("Not connected to JACK.");
	LockUIJackNotConnected();
	ToggleJackConnectDisconnectMenuItem(!Jack::IsJackConnected());
}

/*
 * Calculates the time between each beat from the tempo received as argument.
 * pTempo: The tempo of the playback, which is used to calculate the beat length.
 * return: The length of a single beat.
 */
float MyFrame::CalculateBeatLength(const int pTempo)
{
	return SECONDS_IN_A_MINUTE / pTempo;
}

/*
 * Initializes the variables to their default value and sets the initial
 * state of the window.
 */
void MyFrame::Initialize()
{
	GlobalVariables::beatTime = 0.0;
	GlobalVariables::beatLength = 0.5;
	GlobalVariables::isRecording = false;
	GlobalVariables::isStartRecording = false;
	GlobalVariables::beats = 4;
	GlobalVariables::beatsToRecord = 4;
	GlobalVariables::currentBeat = 1;
	GlobalVariables::tempo = 120;
	GlobalVariables::beatLength = CalculateBeatLength(GlobalVariables::tempo);
	GlobalVariables::isRunning = false;
	isMetronomeActive = false;
	InitializeSamples();
	LockUIJackNotConnected();
	ToggleJackConnectDisconnectMenuItem(!Jack::IsJackConnected());
}

/*
 * Initializes the variables and vector associated with the recorded samples.
 */
void MyFrame::InitializeSamples()
{
	GlobalVariables::sampleIndex = 0;
	GlobalVariables::samples.clear();
	listBoxSamples->Clear();
}

/*
 * Starts the playback of the recorded samples to JACK.
 */
void MyFrame::StartPlayback()
{
	GlobalVariables::beatTime = 0.0;
	GlobalVariables::currentBeat = 1;
	GlobalVariables::isRunning = true;
	// Starts playing the recorded samples from the beginning too.
	for(int i = 0; i < GlobalVariables::samples.size(); i++)
	{
		GlobalVariables::samples[i].ResetPlayIndex();
	}
	LockUIPlay();
	buttonPlay->SetLabel("Pause");
	
	UpdateBeatSignals();
	Logging::PrintLogMessage("Playback started.", LogMessageType::Playback);
}

/*
 * Stops the playback of the recorded samples to JACK.
 */
void MyFrame::StopPlayback()
{
	GlobalVariables::isRunning = false;
	UnlockUIPlay();
	buttonPlay->SetLabel("Play");
	Logging::PrintLogMessage("Playback stopped.", LogMessageType::Playback);
}

/*
 * Start recording the data coming from the JACK input.
 * Creates a new port to save the recorded sample data to.
 */
void MyFrame::StartRecording()
{
	if(GlobalVariables::isRecording)
	{
		Logging::PrintLogMessage("Recording already active.", LogMessageType::Record);
	}
	else
	{
		GlobalVariables::isStartRecording = true;
		Sample tempSample;
		GlobalVariables::samples.push_back(tempSample);
		
		if(GlobalVariables::samples[GlobalVariables::sampleIndex].RegisterJackPort(Jack::GetClient(), std::string(textCtrlSampleName->GetValue()), false))
		{
			GlobalVariables::sampleIndex++;
			
			LockUIRecord();
			buttonRecord->SetLabel("Recording...");
			// The UI has to be locked when the recording is activated,
			// but the actual recording only starts on beat 1.
			Logging::PrintLogMessage("Recording will start at the next beat 1.", LogMessageType::Record);
		}
		else
		{
			GlobalVariables::isStartRecording = false;
			GlobalVariables::samples.pop_back();
			// The UI has to be locked when the recording is activated,
			// but the actual recording only starts on beat 1.
			Logging::PrintLogMessage("The JACK port could not be registered, recording has been cancelled.", LogMessageType::Error);
		}
	}
}

/*
 * Stops the recording from the JACK input.
 * Connects the newly recorded sample to the same outputs as the main output.
 */
void MyFrame::StopRecording()
{
	if(GlobalVariables::isRecording)
	{
		listBoxSamples->Append(GlobalVariables::samples[GlobalVariables::sampleIndex - 1].GetName());
		GlobalVariables::samples[GlobalVariables::sampleIndex - 1].SetIsRecording(false);
		GlobalVariables::isRecording = false;
		GlobalVariables::isStopRecording = true;
		
		// Connect the sample output to the same inputs as the main channel.
		int connections = Jack::HasOutputConnections();
		if(connections > 0)
		{
			const char **inputPorts = Jack::GetConnections();
			
			for(int i = 0; i < connections; i++)
			{
				if(GlobalVariables::samples[GlobalVariables::sampleIndex - 1].ConnectOutputToInput(Jack::GetClient(), Jack::GetClientName(), inputPorts[i]))
				{
					Logging::PrintLogMessage(std::string("The sample has been connected to the input port: ") + std::string(inputPorts[i]) + std::string("."), LogMessageType::Playback);
				}
				else
				{
					Logging::PrintLogMessage(std::string("The sample could not be connected to the input port: ") + std::string(inputPorts[i]) + std::string("."), LogMessageType::Error);
				}
			}
			Jack::FreeInputPorts(inputPorts);
		}
		else
		{
			Logging::PrintLogMessage("The sample could not be connected to the main output port.", LogMessageType::Error);
		}
		
		UnlockUIRecord();
		buttonRecord->SetLabel("Record");
		Logging::PrintLogMessage("Recording stopped.", LogMessageType::Record);
	}
	else
	{
		Logging::PrintLogMessage("Recording already inactive.", LogMessageType::Record);
	}
}

/*
 * Updates the visual and sounds signals of the tempo.
 * This includes the beat progress gauge, the metronome click, the beat number
 * and the visual click.
 */
void MyFrame::UpdateBeatSignals()
{
	gaugeBeatProgress->SetValue(0);
	if(isMetronomeActive)
	{
		soundMetronomeClick->Play();
	}
	
	
	staticTextBeatCountNumber->SetLabel(std::to_string(GlobalVariables::currentBeat));
	ShowHideMetronomeClickSignal(true);
}

/*
 * Locks the UI controls that can't be used while playback is active.
 */
void MyFrame::LockUIPlay()
{
	spinCtrlBeatCount->Disable();
	spinCtrlTempo->Disable();
	buttonRecord->Enable();
	spinCtrlBeatsToRecord->Enable();
	textCtrlSampleName->Enable();
	
	wxMenuItem *connectJackMenuItem = menuFile->FindItem(wxControlIDs::ID_Connect_Jack);
	wxMenuItem *disconnectJackMenuItem = menuFile->FindItem(wxControlIDs::ID_Disconnect_Jack);
	connectJackMenuItem->Enable(false);
	disconnectJackMenuItem->Enable(false);
}

/*
 * Unlocks the UI controls that can be used while playback is not active.
 */
void MyFrame::UnlockUIPlay()
{
	spinCtrlBeatCount->Enable();
	spinCtrlTempo->Enable();
	buttonRecord->Disable();
	spinCtrlBeatsToRecord->Enable();
	textCtrlSampleName->Enable();
	
	wxMenuItem *connectJackMenuItem = menuFile->FindItem(wxControlIDs::ID_Connect_Jack);
	wxMenuItem *disconnectJackMenuItem = menuFile->FindItem(wxControlIDs::ID_Disconnect_Jack);
	connectJackMenuItem->Enable(!Jack::IsJackConnected());
	disconnectJackMenuItem->Enable(Jack::IsJackConnected());
}

/*
 * Locks the UI controls that can't be used while recording is active.
 */
void MyFrame::LockUIRecord()
{
	//spinCtrlBeatCount->Disable();
	//spinCtrlTempo->Disable();
	buttonPlay->Disable();
	buttonRecord->Disable();
	spinCtrlBeatsToRecord->Disable();
	textCtrlSampleName->Disable();
	buttonDeleteSample->Disable();
	buttonDeleteAllSamples->Disable();
}

/*
 * Unlocks the UI controls that can be used while recording is not active.
 */
void MyFrame::UnlockUIRecord()
{
	//spinCtrlBeatCount->Enable();
	//spinCtrlTempo->Enable();
	buttonPlay->Enable();
	buttonRecord->Enable();
	spinCtrlBeatsToRecord->Enable();
	textCtrlSampleName->Enable();
	buttonDeleteSample->Enable();
	buttonDeleteAllSamples->Enable();
}

/*
 * Locks the UI controls that can't be used while Jack is not connected.
 */
void MyFrame::LockUIJackNotConnected()
{
	buttonPlay->Disable();
	buttonRecord->Disable();
}

/*
 * Unlocks the UI controls that can be used while Jack is connected.
 */
void MyFrame::UnlockUIJackConnected()
{
	buttonPlay->Enable();
	buttonRecord->Disable();
}

/*
 * Toggles the "Connect to Jack" and "Disconnect from Jack" menu item to enable one
 * and disable the other depending on the value received as argument.
 * pIsConnect: 	True if connection is allowed and disconnection not allowed,
 * 				False if disconnection is allowed and connection not allowed.
 */
void MyFrame::ToggleJackConnectDisconnectMenuItem(const bool pIsConnect)
{
	wxMenuItem *connectJackMenuItem = menuFile->FindItem(wxControlIDs::ID_Connect_Jack);
	wxMenuItem *disconnectJackMenuItem = menuFile->FindItem(wxControlIDs::ID_Disconnect_Jack);
	
	connectJackMenuItem->Enable(pIsConnect);
	disconnectJackMenuItem->Enable(!pIsConnect);
}

/*
 * Show or hide the metronome click visual signal (Green circle).
 * isShown:		If true, the signal is made visible,
 * 				if false, the signal is hidden.
 */
void MyFrame::ShowHideMetronomeClickSignal(const bool isShown)
{
	if(isShown)
	{
		bitmapMetronomeClickSignal->Show();
	}
	else
	{
		bitmapMetronomeClickSignal->Hide();
	}
}

/*
 * Show or hide the record signal (Red circle outline).
 * isShown:		If true, the signal is made visible,
 * 				if false, the signal is hidden.
 */
void MyFrame::ShowHideRecordSignal(const bool isShown)
{
	if(isShown)
	{
		bitmapRecordSignal->Show();
	}
	else
	{
		bitmapRecordSignal->Hide();
	}
}

/*
 * When the play button is pressed.
 * Toggles the playback of the recorded samples on JACK.
 * pEvent: The event that called the method.
 */
void MyFrame::OnPlay(wxCommandEvent& pEvent)
{
	if(GlobalVariables::isRunning)
	{
		StopPlayback();
	}
	else
	{
		StartPlayback();
	}
}

/*
 * When the record button is pressed.
 * Toggles the recording of the audio received from JACK.
 * pEvent: The event that called the method.
 */
void MyFrame::OnRecord(wxCommandEvent& pEvent)
{
	// Only allow recording when the playback is also running.
	if(GlobalVariables::isRunning)
	{
		if(GlobalVariables::isRecording)
		{
			StopRecording();
		}
		else
		{
			StartRecording();
		}
	}
	else
	{
		Logging::PrintLogMessage("Recording can only be activated while playback is also running.", LogMessageType::Record);
	}
}

/*
 * When the delete sample button is pressed.
 * Deletes the sample that is selected in the sample list and unregisters its output ports.
 * pEvent: The event that called the method.
 */
void MyFrame::OnDeleteSample(wxCommandEvent& pEvent)
{
	if(listBoxSamples->GetCount() > 0)
	{
		int selectedIndex = listBoxSamples->GetSelection();
		if(selectedIndex != wxNOT_FOUND)
		{
			if(GlobalVariables::samples[selectedIndex].UnregisterJackPort(Jack::GetClient()))
			{
				GlobalVariables::samples.erase(GlobalVariables::samples.begin() + selectedIndex);
				listBoxSamples->Delete(selectedIndex);
				// The sampleNameIndex variable is not decremented here, since it is used only to create names.
				GlobalVariables::sampleIndex--;
				Logging::PrintLogMessage("Port unregistered and sample deleted successfully.", LogMessageType::Information);
			}
			else
			{
				Logging::PrintLogMessage("Could not unregister the port and remove the sample.", LogMessageType::Error);
			}
		}
	}
}

/*
 * When the delete all samples button is pressed.
 * Deletes all the samples from the sample list and unregistered all output ports.
 * pEvent: The event that called the method.
 */
void MyFrame::OnDeleteAllSamples(wxCommandEvent& pEvent)
{
	if(listBoxSamples->GetCount() > 0)
	{
		bool success = true;
		
		for(int i = 0; i < GlobalVariables::samples.size(); i++)
		{
			if(GlobalVariables::samples[i].UnregisterJackPort(Jack::GetClient()))
			{
				Logging::PrintLogMessage("Port unregistered and sample deleted successfully.", LogMessageType::Information);
			}
			else
			{
				Logging::PrintLogMessage("Could not unregister the port and remove the sample.", LogMessageType::Error);
				success = false;
			}
		}
		
		// The samples are initialized no matter if the whole deletion was successful or not, to prevent keeping incomplete data.
		InitializeSamples();
		
		if(success)
		{
			Logging::PrintLogMessage("Ports unregistered and samples deleted successfully.", LogMessageType::Information);
		}
		else
		{
			Logging::PrintLogMessage("Some ports could not be unregistered and some samples could not be removed.", LogMessageType::Error);
		}
	}
}

/*
 * When the metronome check box changes state.
 * Toggles the playing of a metronome click on each beat.
 * pEvent: The event that called the method.
 */
void MyFrame::OnMetronome(wxCommandEvent& pEvent)
{
	isMetronomeActive = pEvent.IsChecked();
	if(isMetronomeActive)
	{
		Logging::PrintLogMessage("Metronome activated.", LogMessageType::Information);
	}
	else
	{
		Logging::PrintLogMessage("Metronome deactivated.", LogMessageType::Information);
	}
}

/*
 * When the tempo spin control value is changed.
 * Sets the new tempo.
 * pEvent: The event that called the method.
 */
void MyFrame::OnTempo(wxCommandEvent& pEvent)
{
	GlobalVariables::tempo = spinCtrlTempo->GetValue();
	GlobalVariables::beatLength = CalculateBeatLength(GlobalVariables::tempo);
}

/*
 * When the beat count spin control value is changed.
 * Update the beat count variable.
 * pEvent: The event that called the method.
 */
void MyFrame::OnBeatCountChanged(wxCommandEvent& pEvent)
{
	GlobalVariables::beats = spinCtrlBeatCount->GetValue();
}

/*
 * When the beats to record spin control value is changed.
 * Update the beats to record variable.
 * pEvent: The event that called the method.
 */
void MyFrame::OnBeatsToRecordChanged(wxCommandEvent& pEvent)
{
	GlobalVariables::beatsToRecord = spinCtrlBeatsToRecord->GetValue();
}

/*
 * Creates a file from the data contained in the .h file of the font.
 * Since wxWidgets doesn't allow for loading a font from data, a file
 * is created to be able to use AddPrivateFont and keep the font bundled
 * into the executable.
 */
std::string MyFrame::GetFontDataAsFilePath()
{
	std::string fontPath = (wxStandardPaths::Get().GetTempDir() + "/" + FONT_PATH_DATA).ToStdString();
	std::ofstream file(fontPath, std::ios::binary);
	
	if(!file)
	{
		return "";
	}
	
	file.write(reinterpret_cast<const char*>(assets_ttf_hack_Hack_Bold_ttf), assets_ttf_hack_Hack_Bold_ttf_len);
	file.close();
	
	return fontPath;
}
