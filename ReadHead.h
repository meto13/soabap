#pragma once
#include <utility>
#include <string>
#include <string_view>

class ReadHead {
public:
	ReadHead() : line{ 1 }, indexInSource{ 0 }, indexOnLine{ 0 }, sourceView{ sourceView } {};

	ReadHead snapshot();

	int line;
	int indexInSource;
	int indexOnLine;

	/// <returns>the character this ReadHead is looking at.</returns>
	char peekCurrent();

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

	std::string_view sourceView;

};