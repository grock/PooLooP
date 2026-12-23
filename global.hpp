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
 * global.hpp.
 * 
 * Global constants, variables and enums.
 */

#ifndef _GLOBAL_HPP_
#define _GLOBAL_HPP_

#include <wx/wx.h>

#include "sample.hpp"

enum LogMessageType
{
	Playback,
	Record,
	Information,
	Warning,
	Error,
	Other,
	Debug,
	None
};

enum wxControlIDs
{
	ID_Window = 1,
	ID_Connect_Jack = 2,
	ID_Play = 3,
	ID_Record = 4,
	ID_Beat_Count = 5,
	ID_Tempo = 6,
	ID_Metronome = 7,
	ID_Beats_To_Record = 8,
	ID_Sample_Name = 9,
	ID_Log = 10,
	ID_Beat_Progress = 11,
	ID_Sample_List = 12,
	ID_Delete_Sample = 13,
	ID_Disconnect_Jack = 14,
	ID_Logo = 15,
	ID_Beat_Counter_Text = 16,
	ID_Delete_All_Samples = 17,
	ID_Beat_Counter_Number = 18,
	ID_Metronome_Click_Signal = 19,
	ID_Beat_Count_Label = 20,
	ID_Tempo_Label = 21,
	ID_Beats_To_Record_Label = 22,
	ID_Sample_Name_Label = 23
};

// Events.
wxDECLARE_EVENT(wxEVT_RECORDING_STARTED, wxCommandEvent);
wxDECLARE_EVENT(wxEVT_RECORDING_ENDED, wxCommandEvent);
wxDECLARE_EVENT(wxEVT_BEAT_PROGRESS_RESETED, wxCommandEvent);
wxDECLARE_EVENT(wxEVT_BEAT_PROGRESSED, wxCommandEvent);
wxDECLARE_EVENT(wxEVT_LOG_MESSAGE_SENT, wxCommandEvent);
wxDECLARE_EVENT(wxEVT_JACK_CONNECTION_LOST, wxCommandEvent);

// General.
const std::string APPLICATION_NAME = "PooLooP";
const std::string APPLICATION_VERSION = "1.0.0"; // To be changed manually before building a new version.
const int WINDOW_WIDTH = 1000;
const int WINDOW_HEIGHT = 500;
// According to the wxWidgets documentation, the function Font::AddPrivateFont
// takes a filename as argument, but it seems that setting the directory also
// work, and then the proper style (Bold, italic, etc) can be set in the
// wxWindow::SetFont function.
const std::string FONT_PATH = "assets/ttf-hack/";
const std::string FONT_PATH_DATA = "pooloop_hack_font.ttf";
//const std::string LOGO_PATH = "assets/pooloop_logo.png";
//const std::string METRONOME_CLICK_SOUND_PATH = "assets/click.wav";
//const std::string METRONOME_CLICK_SIGNAL_PATH = "assets/metronome_click_signal.png";
//const std::string RECORD_SIGNAL_PATH = "assets/record_signal.png";

// Volume.
const float GAIN_DROP = 0.1;
const int GAIN_DROP_DURATION = 20; // Milliseconds.

class GlobalVariables
{
	private:
	protected:
	public:
		GlobalVariables() = delete;
		
		// Timing, playback and record variables.
		static float beatTime;
		static float beatLength;
		static bool isStartRecording; // Since the application starts recording on beat one only, this variable is used to define that the recording is set to start on the next beat 1. Then the isRecording variable will be set to true.
		static bool isStopRecording; // When the recording is stopped, the frames of audio that were received just before also need to be saved in the sample, so this variable allows for knowing that the recording just stopped to effectively do so.
		static int beats;
		static int beatsToRecord;
		static int currentBeat;
		static int tempo;
		static bool isRecording;
		static bool isRunning;
		static int sampleIndex; // The index of the next sample to add in the sample list.
		static int longestSampleSize;
		static std::vector<Sample> samples; // Contains the samples recorded by the user.
};

#endif // _GLOBAL_HPP_
