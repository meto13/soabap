#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <variant>
#include "PrimitiveTypes.h"
#include "TokenTypes.h"
#include "Tokens.h"
#include <utility>

class ReadHead {
public:
	ReadHead() : currentLine{ 1 }, currentIndexInSource{ 0 }, currentPosOnLine{ 1 } {};

	ReadHead snapshot();

	/// <param name="old">A ReadHead that, position-wise, must be smaller than this ReadHead.</param>
	/// <returns>First: how many lines forward this is relative to old, 
	/// Second: the distance between this position in the source and the old's position in the source</returns>
	std::pair<int, int> traveledLineAndPos(ReadHead old);

private:
	int currentLine;
	int currentIndexInSource;
	int currentPosOnLine;

	ReadHead(int line, int index, int posOnLine) 
		: currentLine{ line }, currentIndexInSource{ index }, currentPosOnLine{ posOnLine } 
	{
	}

};

class Tokenizer {
public:
	void scan();

	Tokenizer() = delete;
	Tokenizer(std::string& source);

	void outputTokens();

private:
	/* 
		if source is changed to a std::string_view, 
		then peekCurrent breaks. 
		check the comment in the method 
	*/
	std::string& source; // the source
	int readerCurrentLine; // readers line-position
	int readerCurrentPos; // reader position (index of source)
	int lexemeStartPos; // the position of the start of the current scanned lexeme
	int readerPosOnLine; // readers position in relation to the current line

	ReadHead readHead;

	std::vector<Token> tokens;

	/// <summary>
	/// Adds a token to the array of tokens.
	/// </summary>
	/// <param name="tok">The token to add.</param>
	void addToken(Token tok);

	/// <returns>
	/// a pair, where: 
	/// <list type="bullet">
	///		<item> 
	///			<description> first: returns the character that was read as if <c>advance()</c> was called prior </description> 
	///		</item>
	///		<item> 
	///			<description> second: if <c>advance()</c> caused the reader to go to the next line </description> 
	///		</item>
	/// </list>
	/// </returns>
	std::pair<char, bool> peekNext();

	/// <summary>
	/// </summary>
	/// <returns>the character the reader is currently looking at.</returns>
	char peekCurrent();

	/// <summary>
	/// Advance the readers position by one character. If the next character is a new line, increase 
	/// the line by one and reset postion on line.
	/// </summary>
	void advance();

	/// <summary>
	/// </summary>
	/// <param name="next">The next character</param>
	/// <returns>true, if the character directly to the right of the reader matches 'next'. 
	/// Else (e.g. when a newline was encountered) false.</returns>
	bool hasNext(char next);

	// ToDo: Maybe put all of these three in one method? 

	HandleTokenResult handleBacktickLiteral();

	HandleTokenResult handleStringTemplate();

	HandleTokenResult handleTextFieldLiteral();

	HandleTokenResult handleNumericLiteral();

	HandleTokenResult handleIdentifierOrKeyword();

};
