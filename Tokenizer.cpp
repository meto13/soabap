#include "Tokenizer.h"
#include <fstream>
#include <iostream>
#include "Helper.h"
#include "Common.h"
#define MAKE_TOKEN(x) x, this->readerCurrentLine, this->readerCurrentLine, this->lexemeStartPos, this->readerCurrentPos 

void Tokenizer::scan() 
{

	char currentChar;
	// i honestly dont know if checking for '\0' is fine and causes no problems 
	while ((currentChar = this->peekCurrent()) != '\0') {

		// Do nothing if we have a comment or newline
		if ((readerPosOnLine == 0 && currentChar == '*') || currentChar == '"' || currentChar == '\n') {
			this->advance();
			continue;
		}
	
		switch (currentChar) {
			// Cases: We have one character which can be mapped directly to a token
			case '.': {
				Token t{ MAKE_TOKEN(TokenType::period) };
				this->addToken(t);
				this->advance();
				continue;
			}
			case '(': {
				Token t{ MAKE_TOKEN(TokenType::open_r_para) };
				this->addToken(t);
				this->advance();
				continue;
			}
			case ')': {
				Token t{ MAKE_TOKEN(TokenType::closed_r_para) };
				this->addToken(t);
				this->advance();
				continue;
			}
			case '=': {
				Token t{ MAKE_TOKEN(TokenType::equal_sign) };
				this->addToken(t);
				this->advance();
				continue;
			}
			case '*': {
				Token t{ MAKE_TOKEN(TokenType::mMULTIPLICATION) };
				this->addToken(t);
				this->advance();
				continue;
			} 
			default: {
				// Cases: We have a character which can not be directly mapped to one token.
				// We need to get the Token itself and the amount of characters the reader
				// has to skip after the token has been created

				HandleTokenResult res{ MAKE_TOKEN(TokenType::uninitialized_token), 1};

				// some language features are whitespace-sensitive so tokenize whitespace
				if (std::isspace(currentChar)) {
					Token t{ MAKE_TOKEN(TokenType::whitespace) };
					res = { t, 1 };
				}
				// might be an identifier or keyword
				else if (isalpha(currentChar)) {
					res = handleIdentifierOrKeyword();
				}
				// might be a string literal
				else if (currentChar == '\'') {
					
				}
				// might be a template string
				else if (currentChar == '|') {
				
				}
				// might be a number literal
				else if (std::isdigit(currentChar)) {

				}
				else if (currentChar == '#' && (this->hasNext('#'))) {
					
				}
				

				// advance the reader by the amount specified by the handler-method
				if (!res.isInitial()) {
					this->addToken(res.token);
					for (int i = 0; i < res.advances; i++) {
						this->advance();
					}
				}
				else {
					std::cerr << "After the current character was evaluated, the resulting Token stayed uninitialized." << std::endl;
					std::cerr << "CHAR: " << this->peekCurrent() << std::endl;
					std::cerr << "Line: " << this->readerCurrentLine << " Position: " << this->readerPosOnLine << std::endl;
					exit(int(ExitCodes::tokenizer_error));
				}
				

			}

			

		}
	}
	
}

Tokenizer::Tokenizer(std::string& source)
	:source{ source },
	readerCurrentLine{ 0 },
	readerCurrentPos{ 0 }, 
	lexemeStartPos{ 0 },
	readerPosOnLine{ 0 },
	readHead{ ReadHead() }
{
}

void Tokenizer::outputTokens()
{
	std::string output;
	std::cout << "TOKENS: " << std::endl;
	for (const Token& t : this->tokens) {
		std::cout << tokenToString(t) << std::endl;
	}
		
}

void Tokenizer::addToken(Token tok) 
{
	this->tokens.push_back(tok);
}

std::pair<char, bool> Tokenizer::peekNext()
{
	char next = source[this->readerCurrentPos + 1];
	bool newLine = false;
	if (next == '\n') {
		next = source[this->readerCurrentPos + 2];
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


bool Tokenizer::hasNext(char next)
{
	std::pair<char, bool> res{ peekNext() };
	if (res.second) return false;
	else return res.first == next;
}

HandleTokenResult Tokenizer::handleBacktickLiteral()
{
	// Docs: https://help.sap.com/doc/abapdocu_752_index_htm/7.52/en-US/abenstring_templates.htm
	// packed numbers are also scanned like that 
	return HandleTokenResult();
}

HandleTokenResult Tokenizer::handleStringTemplate()
{
	// Docs: https://help.sap.com/doc/abapdocu_752_index_htm/7.52/en-US/abenstring_templates.htm
	return HandleTokenResult();
}

HandleTokenResult Tokenizer::handleTextFieldLiteral()
{
	// Docs: https://help.sap.com/doc/abapdocu_752_index_htm/7.52/en-US/abenstring_templates.htm
	return HandleTokenResult();
}

HandleTokenResult Tokenizer::handleNumericLiteral()
{
	// Docs: https://help.sap.com/doc/abapdocu_752_index_htm/7.52/en-US/abenstring_templates.htm
	return HandleTokenResult();

}

HandleTokenResult Tokenizer::handleIdentifierOrKeyword()
{
	// we start at the first letter and we retrive that one

	// then we advance as long as we hit a whitespace. we DONT ADVANCE afterwards since whitespaces 
	// also need to be tokenized (reader is then looking at whitespace and it will be read next scan-loop iteration)
	return HandleTokenResult();
}

ReadHead ReadHead::snapshot()
{
	return ReadHead(this->currentLine, this->currentIndexInSource, this->currentPosOnLine);
}

std::pair<int, int> ReadHead::traveledLineAndPos(ReadHead old)
{
	int travLines{this->currentLine - old.currentLine};
	int travPos{this->currentIndexInSource - old.currentIndexInSource};
	return { travLines, travPos };
}


