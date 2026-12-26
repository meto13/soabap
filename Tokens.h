#pragma once

#define KEYWORD(x) "Keyword("#x")"

struct ValueToken {
	TokenType type;

	int startLine;
	int endLine;
	int startPos;
	int endPos;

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
	case TokenType::whitespace:
		return "WHITESPACE";
	case TokenType::identifier:
		return "IDENTIFIER(" + t.value + ")";
	case TokenType::kDATA:
		return KEYWORD(DATA);
	case TokenType::string_literal:
		return "STRING_LITERAL(" + t.value + ")";
	case TokenType::fixed_length_char_literal:
		return "FIXED_LENGTH_CHAR_LITERAL(" + t.value + ")";
	case TokenType::kTYPE:
		return KEYWORD(TYPE);
	case TokenType::kWRITE:
		return KEYWORD(WRITE);
	default:
		return "UNKNOWN TOKEN";
	}
}
