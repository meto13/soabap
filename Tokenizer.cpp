#include "Tokenizer.h"
#include <fstream>
#include <iostream>
#include "Helper.h"
#define MAKE_TOKEN(x) x, this->readerCurrentLine, this->readerCurrentLine, this->lexemeStartPos, this->readerCurrentPos 

void Tokenizer::scan() {

	char currentChar;
	while ((currentChar = this->peekCurrent()) != '\0') {

		// Do nothing if we have a comment
		if ((readerPosOnLine == 0 && currentChar == '*') || currentChar == '"' || currentChar == '\n') {
			this->advance();
			continue;
		}

		switch (currentChar) {
			case '.': {
				Token t{ MAKE_TOKEN(TokenType::period) };
				this->addToken(t);
				break;
			}
			case '(': {
				Token t{ MAKE_TOKEN(TokenType::open_r_para) };
				this->addToken(t);
				break;
			}
			case ')': {
				Token t{ MAKE_TOKEN(TokenType::closed_r_para) };
				this->addToken(t);
				break;
			}
			case '=': {
				Token t{ MAKE_TOKEN(TokenType::equal_sign) };
				this->addToken(t);
				break;
			}
			case '*': {
				Token t{ MAKE_TOKEN(TokenType::mMULTIPLICATION) };
				this->addToken(t);
				break;
			}
		}
		this->advance();
	}
	
}

Tokenizer::Tokenizer(std::string& source)
	:source{ source },
	readerCurrentLine{ 0 },
	readerCurrentPos{ 0 }, 
	lexemeStartPos{ 0 },
	readerPosOnLine{ 0 }
{
}

void Tokenizer::outputTokens()
{
	std::string output;
	std::cout << "TOKENS: " << std::endl;
	for (const Token& t : this->tokens) {
		switch (t.type) {
			case TokenType::period:
				output = ".";
				break;
			case TokenType::comment_star:
				output = "*-Comment";
				break;
			case TokenType::comment_quote:
				output = "\"-Comment";
				break;
			case TokenType::open_r_para:
				output = "(";
				break;
			case TokenType::closed_r_para:
				output = ")";
				break;
			default:
				output = "UNKNOWN TOKEN";
				break;
		}
		std::cout << output << std::endl;
	}
}

void Tokenizer::addToken(Token tok) {
	this->tokens.push_back(tok);
}

char Tokenizer::peekCurrent()
{
	// For some reason this is necessary if source is a std::string_view.
	// Should it not be possible to access the last index of a string_view? why would it break??
	//	if (this->readerCurrentPos >= this->source.length()) {
	//		return '\0';
	//	}
	char c = this->source[this->readerCurrentPos];
	return c;
}

void Tokenizer::advance()
{
	this->readerCurrentPos++;
	this->readerPosOnLine++;

	// If character after increase is new-line, then increase line and reset currentOnLine
	if (this->peekCurrent() == '\n')
	{
		this->readerCurrentPos++;
		this->readerPosOnLine = 0;

		this->readerCurrentLine++;
	}
}


Token makeToken(TokenType type, std::string value, int startLine, int endLine, int startPos, int endPos) {
	return Token(type);
}

PrimitiveValueToken makePrimitiveValueToken(Token t, PrimitiveType primType) {
	return PrimitiveValueToken();
}
