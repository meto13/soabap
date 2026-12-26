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
	/* 
		if source is changed to a std::string_view, 
		then peekCurrent breaks. 
		check the comment in the method 
	*/
	std::string_view& source; // the source

	ReadHead readHead;

	std::vector<ValueToken> tokens;

	/// <summary>
	/// Adds a token to the array of tokens.
	/// </summary>
	/// <param name="tok">The token to add.</param>
	void addToken(ValueToken tok);

	// ToDo: Maybe put all of these three in one method? 

	ValueToken handleBacktickLiteral();

	ValueToken handleStringTemplate();
	
	ValueToken handleTextFieldLiteral();
	
	ValueToken handleNumericLiteral();

	ValueToken handleIdentifierOrKeyword();

};
