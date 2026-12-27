#include "Tokenizer.h"
#include <fstream>
#include <iostream>
#include "Helper.h"
#include "Common.h"
#include "Keywords.h"
#include <cassert>
#define MAKE_TOKEN(x) x, this->readHead.line, this->readHead.line, this->readHead.indexInSource, this->readHead.indexInSource 

void Tokenizer::scan() 
{

	char currentChar;
	// i honestly dont know if checking for '\0' is fine and causes no problems 
	while ((currentChar = readHead.peekCurrent()) != '\0') {

		if (readHead.peekCurrent() == '\n') {
			readHead.jumpBeginningNextLine();
			continue;
		}

		// Do nothing if we have a comment 
		else if ((this->readHead.indexOnLine == 0 && currentChar == '*') || currentChar == '"') {
			readHead.jumpBeginningNextLine();
			continue;
		}

		switch (currentChar) {
			// here are basically all characters that can be directly mapped to a token
			case '.': {
				ValueToken t{ MAKE_TOKEN(TokenType::period) };
				this->addToken(t);
				readHead.advanceOnLine();
				continue;
			}
			case '(': {
				ValueToken t{ MAKE_TOKEN(TokenType::open_r_para) };
				this->addToken(t);
				readHead.advanceOnLine();
				continue;
			}
			case ')': {
				ValueToken t{ MAKE_TOKEN(TokenType::closed_r_para) };
				this->addToken(t);
				readHead.advanceOnLine();
				continue;
			}
			case '=': {
				ValueToken t{ MAKE_TOKEN(TokenType::equal_sign) };
				this->addToken(t);
				readHead.advanceOnLine();
				continue;
			}
			case '*': {
				ValueToken t{ MAKE_TOKEN(TokenType::mMULTIPLICATION) };
				this->addToken(t);
				readHead.advanceOnLine();
				continue;
			} 
			case '\'': {
				this->addToken(handleTextFieldAndStringLiteral('\''));
				continue;
			}
			case '`': {
				this->addToken(handleTextFieldAndStringLiteral('`'));
				continue;
			}
			case '-': {
				ValueToken t{ MAKE_TOKEN(TokenType::mMINUS) };
				this->addToken(t);
				continue;
			}
			case '+': {
				ValueToken t{ MAKE_TOKEN(TokenType::mPLUS) };
				this->addToken(t);
				continue;
			}
			default: {
				// here are all multi-character tokens, literals and the space

				// some language features are whitespace-sensitive so tokenize whitespace
				if (std::isspace(currentChar)) {
					ValueToken t{ MAKE_TOKEN(TokenType::whitespace) };
					this->addToken(t);
					readHead.advanceOnLine();
				}
				// might be an identifier or keyword
				else if (isalpha(currentChar)) {
					this->addToken(handleIdentifierOrKeyword());
				}
				// might be a template string
				else if (currentChar == '|') {
					std::cerr << "Unsupported token" << std::endl;
					std::abort();
				}
				// might be a number literal
				else if (std::isdigit(currentChar)) {
					this->addToken(handleNumericLiteral());
				}
				// just skip pragmas for now
				else if (currentChar == '#' && (this->readHead.hasNextOnLine('#'))) {
					readHead.advanceOnLine();
					readHead.advanceOnLine();
				}
				else {
					// maybe use logging later?
					std::cerr << "After the current character was evaluated, the resulting Token stayed uninitialized." << std::endl;
					std::cerr << "CHAR: " << readHead.peekCurrent() << std::endl;
					std::cerr << "Line: " << this->readHead.line << " Position: " << this->readHead.indexOnLine << std::endl;
					exit(int(ExitCodes::tokenizer_error));
				}

			}

			

		}
	}
	
}

Tokenizer::Tokenizer(std::string_view& source)
	:source{ source },
	readHead{ ReadHead(source) }
{
}

void Tokenizer::outputTokens()
{
	std::string output;
	std::cout << "TOKENS: " << std::endl;
	for (const ValueToken& t : this->tokens) {
		std::cout << tokenToString(t) << std::endl;
	}
		
}

void Tokenizer::addToken(ValueToken tok)
{
	this->tokens.push_back(tok);
}

ValueToken Tokenizer::handleTextFieldAndStringLiteral(char delim)
{
	/*
	* String-litral uses ` and produces a variable of type STRING.
	* TextField-literal uses ' and produces a variable of type C with a fixed length, capped at 255
	* Both can escape their respective delimiter by writing the delimiter twice.
	*	E.g.: 'This i''s escaped' (This i's escaped)
	* Both do not support multi-line-strings
	*/

	TokenType tt{ TokenType::uninitialized_token };

	if (delim == '\'') {
		tt = TokenType::fixed_length_char_literal;
	}
	else if (delim == '`') {
		tt = TokenType::string_literal;
	}
	
	assert(tt != TokenType::uninitialized_token && "delimiter must be either ' or `. Cannot proceed. Exiting...");

	ReadHeadLocation old = readHead.snapshot();
	std::string contents;
	readHead.advanceOnLine(); // go one further of delimiter and onto first actual character
	char currentChar;
	bool properlyClosed = false;

	while ((currentChar = readHead.peekCurrent()) != '\n') {
		
		if (currentChar == delim) {
			if (readHead.hasNextOnLine(delim)) {
				// the delimiter was escaped
				contents += delim;
				readHead.advanceOnLine(); // advance to escaped delimiter
				readHead.advanceOnLine(); // go one further to next character
			}
			else {
				// there is no escaped delimiter so this must be the end
				readHead.advanceOnLine(); // go one further of end-delimiter
				properlyClosed = true;

				// break because we are finished
				break;
			}
		}
		else {
			contents += currentChar;
			readHead.advanceOnLine();
		}
	}

	assert(properlyClosed && "String-literal or TextField-literal was not properly closed.");
	return ValueToken{ tt, old.line, readHead.line, old.indexOnLine, readHead.indexOnLine, contents };
}


ValueToken Tokenizer::handleStringTemplate()
{
	// Docs: https://help.sap.com/doc/abapdocu_752_index_htm/7.52/en-US/abenstring_templates.htm
	// '|' are multiline
	return ValueToken();
}

ValueToken Tokenizer::handleNumericLiteral()
{
	// Docs: https://help.sap.com/doc/abapdocu_752_index_htm/7.52/en-US/abenstring_templates.htm
	// The sign is ignored. If there was a sign (either + or -), then that will be 
	// processed in the analyzer.
	// Allowed characters are numbers only (decimal points are not handled here since floats 
	// are actually initialized like a TextField (e.g.: lv_f = '123.567'))
	// Mulit-line initialization is also not supported

	std::string contents;
	char currentChar;
	ReadHeadLocation old = readHead.snapshot();

	// add all digits to contents and halt when encountering a different character (e.g. a period)
	while (std::isdigit(currentChar = readHead.peekCurrent())) {
		contents += currentChar;
		readHead.advanceOnLine();
	}

	return {TokenType::numeric_literal, old.line, readHead.line, old.indexOnLine, readHead.indexOnLine, contents };
}

ValueToken Tokenizer::handleIdentifierOrKeyword()
{
	// we start at the first letter and we retrive that one
	std::string kwOrIdent;
	char current = readHead.peekCurrent();
	ReadHeadLocation old = readHead.snapshot();

	bool containsMinus = false;
	
	bool isKeyword = false;

	// identifiers can contain letters (A-Z), numbers, an underscore, '<', '>' and '/'
	// ... can start with an underscore or letter
	// ... can have a namespace-prefix that is at least 3 characters enclosed by '/'
	// ... can be 30 characters long
	// ... are not case sensitive

	// identifier can contain:
	//	A-Z, 0-9, '_', '/' (namespace-prefix), a maximum of 30 characters, '<' and '>' (as they are part of the
	//	name for a field symbol)

	// keywords can contain:
	//	A-Z, '-' (e.g. MOVE-CORRESPONDING)

	// TODO: This needs to be simplified at some point because it is not easy to tell where e.g. the 
	// readHead ends up after 
	while (std::isalnum(current) || current == '-' || current == '/' || current == '_' || current == '<' || current == '>') {
		current = readHead.peekCurrent();
		if (std::isspace(current) || current == '.') {
			break;
		}
		else if (current == '-') {
			containsMinus = true;
		}
			

		kwOrIdent += current;
		readHead.advanceOnLine();
	}

	// Check whether the full text matches a keyword or not 
	kwOrIdent = Helper::toUpperCase(kwOrIdent);
	isKeyword = keywordsAndTokenType.existsInLeft(kwOrIdent);
	if (isKeyword) {
		TokenType tt = keywordsAndTokenType.getLeftKey(kwOrIdent).value();
		return { tt, old.line, this->readHead.line, old.indexInSource, this->readHead.indexInSource };
	}
	else {
		
		// indentifiers are not allowed to contain a minus
		if (containsMinus) {
			// this needs to be handled properly at some point
			// i think its better if this still gets tokenized so that the error can get
			// produced in the analyzer (2026.12.27). i think thats better for future IDE support
			std::cerr << "Invalid indetifier name: '" << kwOrIdent << "'. Exiting..." << std::endl;
			exit((int)ExitCodes::tokenizer_error);
		}
		ValueToken vt{
			TokenType::identifier, old.line,
			this->readHead.line, old.indexInSource,
			this->readHead.indexInSource, kwOrIdent };
		return vt;
	}

}


