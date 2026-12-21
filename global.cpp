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
 * KrocK - 2026-03-20
 * 
 * global.cpp.
 * 
 * Global constants, variables and enums.
 */

#include "global.hpp"

// Events.
wxDEFINE_EVENT(wxEVT_RECORDING_STARTED, wxCommandEvent);
wxDEFINE_EVENT(wxEVT_RECORDING_ENDED, wxCommandEvent);
wxDEFINE_EVENT(wxEVT_BEAT_PROGRESS_RESETED, wxCommandEvent);
wxDEFINE_EVENT(wxEVT_BEAT_PROGRESSED, wxCommandEvent);
wxDEFINE_EVENT(wxEVT_LOG_MESSAGE_SENT, wxCommandEvent);
wxDEFINE_EVENT(wxEVT_JACK_CONNECTION_LOST, wxCommandEvent);

// These are all static variables.
float GlobalVariables::beatTime = 0.0;
float GlobalVariables::beatLength = 0.5;
bool GlobalVariables::isStartRecording = false;
bool GlobalVariables::isStopRecording = false;
int GlobalVariables::beats = 4;
int GlobalVariables::beatsToRecord = 4;
int GlobalVariables::currentBeat = 1;
int GlobalVariables::tempo = 120;
bool GlobalVariables::isRecording = false;
bool GlobalVariables::isRunning = false;
int GlobalVariables::sampleIndex = 0;
std::vector<Sample> GlobalVariables::samples;
