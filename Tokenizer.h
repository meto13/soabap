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

	ValueToken handleBacktickLiteral();

	ValueToken handleStringTemplate();
	
	ValueToken handleTextFieldLiteral();
	
	ValueToken handleNumericLiteral();

	ValueToken handleIdentifierOrKeyword();

};
