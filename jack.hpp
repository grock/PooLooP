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
 * jack.hpp.
 * 
 * Manages everything related to JACK.
 */

#ifndef _JACK_HPP_
#define _JACK_HPP_

#include <cstring>
#include <string>
#include <vector>

#include <jack/jack.h>

#include "global.hpp"
#include "logging.hpp"
#include "sample.hpp"

class Jack
{
	private:
		// The pointers here are managed by JACK, there is no need to free them manually.
		static jack_port_t *inputPort;
		static jack_port_t *outputPort;
		static jack_client_t *client;
		static const char *client_name;
		static const char *server_name;
		static jack_options_t options;
		static jack_status_t status;
		static bool isJackConnected;
		static float delta;
		static int recordedBeats;
		// I wouldn't normally add a reference to wxWidgets in a class that has nothing to do with UI, but since it already posts wxWidgets events anyway, it seems fair.
		// It also seems much simpler to check the delta time using this compared to std::chrono.
		static wxStopWatch loopTimer;
		static float gain; // This is the volume of the sound samples.
	protected:
	public:
		Jack();
		~Jack();
		
		static bool InitializeJack();
		static bool CloseJack();
		static int Process(jack_nframes_t nframes, void *arg);
		static void JackShutdown(void *arg);
		static jack_client_t *GetClient();
		static const char *GetClientName();
		static bool IsJackConnected();
		static int HasOutputConnections();
		static const char **GetConnections();
		static void FreeInputPorts(const char **pInputPorts);
};

#endif // _JACK_HPP_
