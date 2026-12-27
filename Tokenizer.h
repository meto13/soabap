#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <variant>
#include "PrimitiveTypes.h"
#include "TokenTypes.h"
#include "Tokens.h"
#include "ReadHead.h"
#include <string_view>
#include <utility>

class Tokenizer {
public:
	void scan();

	Tokenizer() = delete;
	Tokenizer(std::string_view& source);

	void outputTokens();

private:
	
	std::string_view& source; // the source

	ReadHead readHead;

	std::vector<ValueToken> tokens;

	/// <summary>
	/// Adds a token to the array of tokens.
	/// </summary>
	/// <param name="tok">The token to add.</param>
	void addToken(ValueToken tok);

	ValueToken handleTextFieldAndStringLiteral(char delim);

	ValueToken handleStringTemplate();
	
	ValueToken handleNumericLiteral();

	ValueToken handleIdentifierOrKeyword();

};
