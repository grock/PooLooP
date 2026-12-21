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
 * Manages printing of log messages.
 */

#include "logging.hpp"

/*
 * Prints a log message in the terminal and in the window.
 * pMessage: The text to print.
 * pLogType: The type of message, which defines what prefix is appended to the message.
 */
void Logging::PrintLogMessage(const std::string &pMessage, const LogMessageType pLogType)
{
	std::string message = "";
	switch(pLogType)
	{
		case Playback:
			message += "|# Playback    #| - ";
			break;
		case Record:
			message += "|# Record      #| - ";
			break;
		case Information:
			message += "|# Information #| - ";
			break;
		case Warning:
			message += "|# Warning     #| - ";
			break;
		case Error:
			message += "|# Error       #| - ";
			break;
		case Other:
			message += "|# Other       #| - ";
			break;
		case Debug:
			message += "|# DEBUG       #| - ";
			break;
		case None:
			message += "|# Unknown     #| - ";
			break;
		default:
			message += "|# Unknown     #| - ";
			break;
	}
	
	message.append(pMessage);
	std::cout << message << std::endl;
	
	// Send the text as an event to write it into the window.
	wxCommandEvent event(wxEVT_LOG_MESSAGE_SENT, wxControlIDs::ID_Window);
	event.SetString(message.data());
	wxPostEvent(wxApp::GetMainTopWindow(), event);
}

/*
 * Overload that takes a single integer as value to print.
 * This only converts the integer to a string and calls the main version of the function.
 * pValue: The integer value to print.
 * pLogType: The type of message, which defines what prefix is appended to the message.
 */
void Logging::PrintLogMessage(const int pValue, const LogMessageType pLogType)
{
	PrintLogMessage(std::to_string(pValue), pLogType);
}

/*
 * Overload that takes a single float as value to print.
 * This only converts the float to a string and calls the main version of the function.
 * pValue: The float value to print.
 * pLogType: The type of message, which defines what prefix is appended to the message.
 */
void Logging::PrintLogMessage(const float pValue, const LogMessageType pLogType)
{
	PrintLogMessage(std::to_string(pValue), pLogType);
}

/*
 * Overload that takes a single double as value to print.
 * This only converts the double to a string and calls the main version of the function.
 * pValue: The double value to print.
 * pLogType: The type of message, which defines what prefix is appended to the message.
 */
void Logging::PrintLogMessage(const double pValue, const LogMessageType pLogType)
{
	PrintLogMessage(std::to_string(pValue), pLogType);
}

/*
 * Overload that takes a vector of strings to concatenate into a single string to print.
 * This only concatenates the content of the vector and calls the main version of the function.
 * pMessages: An vector of strings to concatenate into a single string.
 * pLogType: The type of message, which defines what prefix is appended to the message.
 */
void Logging::PrintLogMessage(const std::vector<std::string> &pMessages, const LogMessageType pLogType)
{
	for(std::string message : pMessages)
	{
		PrintLogMessage(message, pLogType);
	}
}
