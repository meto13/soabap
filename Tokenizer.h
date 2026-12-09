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
	Tokenizer(std::string_view source);

	void outputTokens();

private:
	std::string_view source;
	int line = 1;
	int current = 0; // current index
	int start = 0; // when a token is scanned then this is the first index of the currently scanned token
	int currentOnLine = 0; // the current index, respecting linebreaks

	std::vector<Token> tokens;

	void addToken(Token tok);
	char consumeCurrent();
	char peekNext();

	/// <summary>
	/// Increases by line index by one. Resets currentOnLine to 0.
	/// </summary>
	void increaseLine();
	/// <summary>
	/// Increase the current index by one. If that results in the index to point
	/// to a new-line (\n), then increaseLine() is called.
	/// </summary>
	void increaseCurrent();
};
