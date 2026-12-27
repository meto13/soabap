#pragma once
#include <string>
#include <vector>
#include "BiMap.h"
#include <string_view>

enum class LogEntryType {
	DEBUG,
	INFORMATION,
	WARNING,
	ERROR,
};

inline std::string_view toString(LogEntryType l) {
	switch(l){
	case LogEntryType::DEBUG: return "DEBUG";
	case LogEntryType::INFORMATION: return "INFORMATION";
	case LogEntryType::WARNING: return "WARNING";
	case LogEntryType::ERROR: return "ERROR";
	default: return "UNKNOWN";
	}
}

enum class AbortOn {
	WARNING,
	ERROR,
	NEVER
};

inline bool operator== (const AbortOn me, const LogEntryType they) {
	if ((me == AbortOn::WARNING && they == LogEntryType::WARNING) || 
		(me == AbortOn::ERROR && they == LogEntryType::ERROR)) {
		return true;
	}
	else {
		return false;
	}
}

inline bool operator== (const LogEntryType me, const AbortOn they) {
	if ((me == LogEntryType::WARNING && they == AbortOn::WARNING) ||
		(me == LogEntryType::ERROR && they == AbortOn::ERROR)) {
		return true;
	}
	else {
		return false;
	}
}

enum class Stage {
	TOKENIZER,
	PARSING,
	BYTECODE_GENERATION,
	VM
};

struct LogEntry {
	LogEntryType type;
	std::string message;
	Stage stage;
	std::string_view file;
	int line;

	std::string toString();
};

class LoggerSOABAP {
public:
	void addMessage(LogEntry entry);
	void setAbortOn(AbortOn ao);
	void printAll();
	LoggerSOABAP() = default;
private:
	std::vector<LogEntry> msgs;
	AbortOn abortOn{ AbortOn::NEVER };
};
