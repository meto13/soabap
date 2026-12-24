#include "Tokenizer.h"
#include <fstream>
#include <iostream>
#include "Helper.h"
#include "Common.h"
#include "Keywords.h"
#define MAKE_TOKEN(x) x, this->readHead.line, this->readHead.line, this->readHead.indexInSource, this->readHead.indexInSource 

void Tokenizer::scan() 
{

	char currentChar;
	// i honestly dont know if checking for '\0' is fine and causes no problems 
	while ((currentChar = this->peekCurrent()) != '\0') {

		// Do nothing if we have a comment or newline
		if ((this->readHead.indexOnLine == 0 && currentChar == '*') || currentChar == '"' || currentChar == '\n') {
			this->advance();
			continue;
		}
	
		switch (currentChar) {
			// Cases: We have one character which can be mapped directly to a token
			case '.': {
				ValueToken t{ MAKE_TOKEN(TokenType::period) };
				this->addToken(t);
				this->advance();
				continue;
			}
			case '(': {
				ValueToken t{ MAKE_TOKEN(TokenType::open_r_para) };
				this->addToken(t);
				this->advance();
				continue;
			}
			case ')': {
				ValueToken t{ MAKE_TOKEN(TokenType::closed_r_para) };
				this->addToken(t);
				this->advance();
				continue;
			}
			case '=': {
				ValueToken t{ MAKE_TOKEN(TokenType::equal_sign) };
				this->addToken(t);
				this->advance();
				continue;
			}
			case '*': {
				ValueToken t{ MAKE_TOKEN(TokenType::mMULTIPLICATION) };
				this->addToken(t);
				this->advance();
				continue;
			} 
			default: {
				// Cases: We have a character which can not be directly mapped to one token.
				// We need to get the Token itself and the amount of characters the reader
				// has to skip after the token has been created

				// some language features are whitespace-sensitive so tokenize whitespace
				if (std::isspace(currentChar)) {
					ValueToken t{ MAKE_TOKEN(TokenType::whitespace) };
					this->addToken(t);
					this->advance();
				}
				// might be an identifier or keyword
				else if (isalpha(currentChar)) {
					this->addToken(handleIdentifierOrKeyword());
				}
				// might be a string literal
				else if (currentChar == '\'') {
					this->advance();
				}
				// might be a template string
				else if (currentChar == '|') {
					this->advance();
				}
				// might be a number literal
				else if (std::isdigit(currentChar)) {
					this->advance();
				}
				else if (currentChar == '#' && (this->hasNext('#'))) {
					this->advance();
					this->advance();
				}
				else {
					std::cerr << "After the current character was evaluated, the resulting Token stayed uninitialized." << std::endl;
					std::cerr << "CHAR: " << this->peekCurrent() << std::endl;
					std::cerr << "Line: " << this->readHead.line << " Position: " << this->readHead.indexOnLine << std::endl;
					exit(int(ExitCodes::tokenizer_error));
				}

			}

			

		}
	}
	
}

Tokenizer::Tokenizer(std::string& source)
	:source{ source },
	readHead{ ReadHead() }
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

std::pair<char, bool> Tokenizer::peekNext()
{
	char next = source[this->readHead.indexInSource + 1];
	bool newLine = false;
	if (next == '\n') {
		next = source[this->readHead.indexInSource + 2];
		newLine = true;
	}

	return { next, newLine };
}

char Tokenizer::peekCurrent()
{
	// For some reason this is necessary if source is a std::string_view.
	// Should it not be possible to access the last index of a string_view? why would it break??
	//	if (this->readerCurrentPos >= this->source.length()) {
	//		return '\0';
	//	}
	char c = this->source[this->readHead.indexInSource];
	return c;
}

void Tokenizer::advance()
{
	this->readHead.indexInSource++;
	this->readHead.indexOnLine++;

	// If character after increase is new-line, then increase line and reset currentOnLine
	if (this->peekCurrent() == '\n')
	{
		this->readHead.indexInSource++;
		this->readHead.indexOnLine = 0;

		this->readHead.line++;
	}
}


bool Tokenizer::hasNext(char next)
{
	std::pair<char, bool> res{ peekNext() };
	if (res.second) return false;
	else return res.first == next;
}

ValueToken Tokenizer::handleBacktickLiteral()
{
	// Docs: https://help.sap.com/doc/abapdocu_752_index_htm/7.52/en-US/abenstring_templates.htm
	// packed numbers are also scanned like that 
	// can be concatenated with &&
	return ValueToken();
}

ValueToken Tokenizer::handleStringTemplate()
{
	// Docs: https://help.sap.com/doc/abapdocu_752_index_htm/7.52/en-US/abenstring_templates.htm
	// '|' are multiline
	return ValueToken();
}

ValueToken Tokenizer::handleTextFieldLiteral()
{
	// Docs: https://help.sap.com/doc/abapdocu_752_index_htm/7.52/en-US/abenstring_templates.htm
	// can be concatenated with &&
	return ValueToken();
}

ValueToken Tokenizer::handleNumericLiteral()
{
	// Docs: https://help.sap.com/doc/abapdocu_752_index_htm/7.52/en-US/abenstring_templates.htm
	return ValueToken();
}

ValueToken Tokenizer::handleIdentifierOrKeyword()
{
	// we start at the first letter and we retrive that one
	std::string kwOrIdent;
	char current = peekCurrent();
	ReadHead old = readHead.snapshot();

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

	// bro what did i do i need to fix this after sleep
	while (std::isalnum(current) || current == '-' || current == '/' || current == '_' || current == '<' || current == '>') {
		current = peekCurrent();
		if (std::isspace(current) || current == '.') {
			break;
		}
		else if (current == '-') {
			containsMinus = true;
		}
			

		kwOrIdent += current;
		this->advance();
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

ReadHead ReadHead::snapshot()
{
	return ReadHead(this->line, this->indexInSource, this->indexOnLine);
}

std::pair<int, int> ReadHead::traveledLineAndPos(ReadHead old)
{
	int travLines{this->line - old.line};
	int travPos{this->indexInSource - old.indexInSource};
	return { travLines, travPos };
}


