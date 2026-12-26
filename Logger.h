#pragma once
#include <string>
#include <vector>

enum class LogEntryType {
	DEBUG,
	INFORMATION,
	WARNING,
	ERROR
};

enum class AbortOn {
	WARNING,
	ERROR,
	NEVER
};

struct LogEntry {
	LogEntryType type;
	std::string message;
};

class Logger {
public:
	void addMessage(LogEntry entry);
	void setAbortOn(AbortOn ao);
private:
	std::vector<LogEntry> msgs();
	AbortOn abortOn = AbortOn::NEVER;
};