#pragma once
#include <utility>
#include <string>
#include <string_view>

struct ReadHeadLocation;

class ReadHead {
public:
	ReadHead() = delete;
	ReadHead(std::string_view sourceView);

	int line;
	int indexInSource;
	int indexOnLine;

	ReadHeadLocation snapshot();

	/// <returns>the character this ReadHead is looking at.</returns>
	char peekCurrent();

	/// <returns>the character this ReadHead would be looking at if advanceOnLine would be called. 
	/// If the end of the current line has already been reached prior to this call, '\n' is returned.</returns>
	char peekNextOnLine();
	
	/// <param name="c">The character to check</param>
	/// <returns>true, if the next character on this line is equal to c. Otherwise false.</returns>
	bool hasNextOnLine(char c);

	/// <summary>
	/// Advances this ReadHead by one character. If the ReadHead is currently pointing at a new-line, nothing happens.
	/// </summary>
	/// <returns>true, if the current character after the advance is NOT a new-line. False if it is a new-line.</returns>
	bool advanceOnLine();

	/// <summary>
	/// Advances this ReadHead to the end of the current line, as if advanceOnLine had been called until it returned false.
	/// </summary>
	void advanceToEndOfLine();

	/// <summary>
	/// Sets this ReadHead to the beginning of the next line. 
	/// </summary>
	void jumpBeginningNextLine();

private:

	ReadHead(int line, int indexInSource, int indexOnLine)
		: line{ line }, indexInSource{ indexInSource }, indexOnLine{ indexOnLine }
	{
	}

	static constexpr int startingLine{ 1 };
	static constexpr int startingIndexSource{ 0 };
	static constexpr int startingIndexLine{ 0 };

	/// <summary>
	/// The source
	/// </summary>
	std::string_view sourceView;

};


struct ReadHeadLocation {
	int line;
	int indexInSource;
	int indexOnLine;
};