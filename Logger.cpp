#include "Logger.h"
#include <iostream>

void LoggerSOABAP::addMessage(LogEntry entry)
{
	msgs.push_back(entry);
	if (abortOn == entry.type) {
		std::abort();
	}
}

void LoggerSOABAP::setAbortOn(AbortOn ao)
{
	abortOn = ao;
}

void LoggerSOABAP::printAll()
{
	for (LogEntry le : msgs) {
		std::cout << le.toString() << std::endl;
	}
}

std::string LogEntry::toString()
{
	std::string formatted;
	std::string logType = static_cast<std::string>(::toString(this->type));
	std::string file = static_cast<std::string>(this->file);
	std::string lineNumber = std::to_string(this->line);
	formatted = "[" + logType + "]" + " " + this->message + " [FILE: " + file + "; LINE: " + lineNumber + "]";
	return formatted;
}

