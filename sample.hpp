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
 * sample.hpp.
 * 
 * Manages a recorded sound sample.
 * 
 * IMPORTANT NOTE: Since there are slight variations in the quantity of samples
 * 		recorded from one sample to another, it is not possible to keep them in
 * 		sync with the metronome and with each other by simply having them loop infinitely.
 * 		This is why the object expects external code to manage and reset its state when
 * 		the time is appropriate.
 */

#ifndef _SAMPLE_HPP_
#define _SAMPLE_HPP_

#include <string>
#include <cstring>
#include <vector>
#include <memory>

#include <jack/jack.h>

class Sample
{
	private:
		/***************************************************************
		 * Static variables. *******************************************
		 **************************************************************/
		static int nameIndex; // This is for preventing name collisions.
		
		/***************************************************************
		 * Regular variables. ******************************************
		 **************************************************************/
		std::string name;
		int beatCount; // The number of beats over which the recording spans.
		int currentBeat; // This value is incremented on each beat that passes.
		bool isRecording;
		std::vector<std::shared_ptr<jack_default_audio_sample_t[]>> data;
		jack_port_t* outputPort; // This pointer is owned by JACK, so there is no need for smart pointers here.
		std::vector<jack_nframes_t> nFramesData;
		
		int playIndex;
		
		/***************************************************************
		 * Regular methods. ********************************************
		 **************************************************************/
		jack_default_audio_sample_t* GetOutputBuffer(int playIndex);
	protected:
	public:
		/***************************************************************
		 * Static methods. *********************************************
		 **************************************************************/
		static std::unique_ptr<jack_default_audio_sample_t[]> GetEmptyInputData(jack_nframes_t pNFrames);
		
		/***************************************************************
		 * Regular methods. ********************************************
		 **************************************************************/
		Sample();
		~Sample();
		
		std::string GetName();
		void SetName(std::string pName);
		int GetBeatCount();
		void SetBeatCount(int pBeatCount);
		bool GetIsRecording();
		void SetIsRecording(bool pIsRecording);
		void IncrementCurrentBeat();
		
		bool IsEmpty();
		bool ReRegisterJackPort(jack_client_t* pJackClient);
		bool RegisterJackPort(jack_client_t* pJackClient, std::string pPortName, bool pIsReconnect);
		bool UnregisterJackPort(jack_client_t* pJackClient);
		bool ConnectOutputToInput(jack_client_t* pJackClient, std::string pClientName, std::string pInputPort);
		void AppendData(std::shared_ptr<jack_default_audio_sample_t[]> pData, jack_nframes_t pNFramesData);
		std::shared_ptr<jack_default_audio_sample_t[]> GetInputData();
		jack_port_t* GetOutputPort();
		void PlayData(float pGain);
		void ClearSound();
		void ResetPlayIndex();
		bool IsReadyToReset();
};

#endif // _SAMPLE_HPP_
