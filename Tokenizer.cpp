#include "Tokenizer.h"
#include <fstream>
#include <iostream>
#define MakeToken(x) x, this->line, this-> line, this->start, this->current 

void Tokenizer::scan() {

	char currentChar;
	while ((currentChar = consumeCurrent()) != '\0') {

		// Do nothing if we have a comment
		if ((currentOnLine == 0 && currentChar == '*') || currentChar == '"') {
			break;
		}

		switch (currentChar) {
			case '.': {
				Token t{ MakeToken(TokenType::period) };
				this->addToken(t);
				break;
			}
			case '(': {
				Token t{ MakeToken(TokenType::open_r_para) };
				this->addToken(t);
				break;
			}
			case ')': {
				Token t{ MakeToken(TokenType::closed_r_para) };
				this->addToken(t);
				break;
			}
			case '=': {
				Token t{ MakeToken(TokenType::equal_sign) };
				this->addToken(t);
				break;
			}
		}

	}
	
}

Tokenizer::Tokenizer(std::string_view source)
	:source{ source },
	line{ 1 },
	current{ 0 },
	start{ 0 },
	currentOnLine{ 0 }
{
}

void Tokenizer::outputTokens()
{
	for (auto t : this->tokens) {
		std::cout << "Token: " << "test" << std::endl;
	}
}

void Tokenizer::addToken(Token tok) {
	this->tokens.push_back(tok);
}

char Tokenizer::consumeCurrent() {
	char cur = this->source[current];
	this->increaseCurrent();
	return cur;
}

char Tokenizer::peekNext() {
	char c;
	if (source[current++] == '\n') {
		c = source[current + 2];
	}

	return source[current++];
}


void Tokenizer::increaseLine() {
	this->line++;
}

void Tokenizer::increaseCurrent() {
	this->current++;
	if (source[current] == '\n') 
	{
		this->increaseLine();
		this->currentOnLine = 0;
	}
}

Token makeToken(TokenType type, std::string value, int startLine, int endLine, int startPos, int endPos) {
	return Token(type);
}

PrimitiveValueToken makePrimitiveValueToken(Token t, PrimitiveType primType) {
	return PrimitiveValueToken();
}
