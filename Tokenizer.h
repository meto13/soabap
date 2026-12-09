#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <variant>
#include "PrimitiveTypes.h"
#include "TokenTypes.h"

struct Token {
	TokenType type;

	int startLine;
	int endLine;
	int startPos;
	int endPos;
};

struct ValueToken : public Token {
	std::string value{ "NO VALUE" };
};

struct PrimitiveValueToken : public ValueToken {
	PrimitiveType primitiveType;
};

Token makeToken(TokenType type, std::string value, int startLine, int endLine, int startPos, int endPos);
PrimitiveValueToken makePrimitiveValueToken(Token t, PrimitiveType primType);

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

	std::vector<Token> tokens;

	/// <summary>
	/// Adds a token to the array of tokens.
	/// </summary>
	/// <param name="tok">The token to add.</param>
	void addToken(Token tok);

	/// <summary>
	/// 
	/// </summary>
	/// <returns>the character the reader would be looking at, if <see cref="advance"/> had
	/// been called prior.</returns>
	char peekNext();

	/// <summary>
	/// </summary>
	/// <returns>the character the reader is currently looking at.</returns>
	char peekCurrent();

	/// <summary>
	/// Advance the readers position by one character. If the next character is a new line, increase 
	/// the line by one and reset postion on line.
	/// </summary>
	void advance();

};
