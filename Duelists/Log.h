#pragma once
#include <string>
#include <vector>

//enum -- enumeration
enum LogType
{
	LOG_DEFAULT,
	LOG_INFO, // 0
	LOG_WARNING, // 1
	LOG_ERROR // 2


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
	static void Seperator();
	static void PrintLog(LogEntry& Entry);


};