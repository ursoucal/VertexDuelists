#include <iostream>
#include "Log.h"

std::vector<LogEntry> Log::LogEntries;

void Log::LogMessage(LogType Type, const std::string& Message)
{
	LogEntry Entry;
	Entry.Type = Type;
	Entry.Message = Message;
	LogEntries.push_back(Entry);
	PrintLog(Entry);

}

void Log::Separator()
{
	std::cout << "----------------" << std::endl;
}

void Log::NewLine()
{
	std::cout << std::endl;
}

void Log::PrintLog(LogEntry& Entry)
{
	std::string color;
	switch (Entry.Type)
	{
	case GAME_LOG_INFO:
		color = "\x1B[32m";  //Green for info
		break;
	case GAME_LOG_WARNING:
		color = "\x1B[33m"; // Yellow for warning
		break;
	case GAME_LOG_ERROR:
		color = "\x1B[91m"; // Red for error
		break;
	case GAME_LOG_DEFAULT:
	default:
		color = "\x1B[37m"; // Default white
		break;
	}

	std::cout << color << Entry.Message << "\033[0m" << std::endl;

}




/*

Text Formatting:
Reset: \x1B[0m (Resets all attributes to default)
Bold: \x1B[1m (Makes the text bold)
Underline: \x1B[4m (Underlines the text)

Text Color Codes:
These codes set the foreground (text) color.

Black: \x1B[30m
Red: \x1B[31m
Green: \x1B[32m
Yellow: \x1B[33m
Blue: \x1B[34m
Magenta: \x1B[35m
Cyan: \x1B[36m
White: \x1B[37m

Background Color Codes:
These codes set the background color.

Black: \x1B[40m
Red: \x1B[41m
Green: \x1B[42m
Yellow: \x1B[43m
Blue: \x1B[44m
Magenta: \x1B[45m
Cyan: \x1B[46m
White: \x1B[47m


*/