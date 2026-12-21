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
 * logging.hpp.
 * 
 * Manages printing of log messages.
 */

#ifndef _LOGGING_HPP_
#define _LOGGING_HPP_

#include <string>
#include <vector>
#include <iostream>

#include <wx/wx.h>

#include "global.hpp"

class Logging
{
	private:
	protected:
	public:
		// This is a class with static members only so it should not be instanciated.
		Logging() = delete;
		
		static void PrintLogMessage(const std::string &pMessage, const LogMessageType pLogType);
		static void PrintLogMessage(const int pValue, const LogMessageType pLogType);
		static void PrintLogMessage(const float pValue, const LogMessageType pLogType);
		static void PrintLogMessage(const double pValue, const LogMessageType pLogType);
		static void PrintLogMessage(const std::vector<std::string> &pMessages, const LogMessageType pLogType);
};

#endif // _LOGGING_HPP_
