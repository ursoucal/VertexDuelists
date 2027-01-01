#pragma once
#include <vector>


//enum  -- enumeration
enum LogType
{
	GAME_LOG_DEFAULT,
	GAME_LOG_INFO,
	GAME_LOG_WARNING, 
	GAME_LOG_ERROR

};

//struct
struct LogEntry 
{
	LogType Type;
	std::string Message;
};


class Log 
{

public:

	static std::vector<LogEntry> LogEntries;
	static void LogMessage(LogType Type, const std::string& Message);
	static void Separator();
	static void NewLine();
	static void PrintLog(LogEntry& Entry);
};

// Log::LogMessage(LOG_INFO, "Character has perished")