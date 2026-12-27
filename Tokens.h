#pragma once
#include "Keywords.h"

#define KW(x) "k" + keywordsAndTokenType.getRightKey(x).value()

struct ValueToken {
	TokenType type;

	int startLine;
	int endLine;
	int startPosOnLine;
	int endPosOnLine;

	std::string value{ "NO VALUE" };
};

constexpr std::string tokenToString(const ValueToken& t)
{
	switch (t.type) {
	case TokenType::period:
		return ".";
	case TokenType::comment_star:
		return "*-Comment";
	case TokenType::comment_quote:
		return "\"-Comment";
	case TokenType::open_r_para:
		return "(";
	case TokenType::closed_r_para:
		return ")";
	case TokenType::equal_sign:
		return "=";
	case TokenType::whitespace:
		return "WHITESPACE";
	case TokenType::identifier:
		return "IDENTIFIER(" + t.value + ")";
	case TokenType::string_literal:
		return "STRING_LITERAL(" + t.value + ")";
	case TokenType::fixed_length_char_literal:
		return "FIXED_LENGTH_CHAR_LITERAL(" + t.value + ")";
	case TokenType::numeric_literal:
		return "NUMERIC_LITERAL(" + t.value + ")";
	default:
		bool r = keywordsAndTokenType.existsInRight(t.type);
		if (r) {
			return KW(t.type);
		}
		else {
			return "UNKNOWN TOKEN";
		}
	}
}
