#pragma once

struct Token {
	TokenType type;

	int startLine;
	int endLine;
	int startPos;
	int endPos;
};


struct HandleTokenResult {
	Token token{ TokenType::uninitialized_token,0,0,0,0 };
	int advances = 0;

	inline bool isInitial() { return token.type == TokenType::uninitialized_token || advances == 0; }
};

struct ValueToken : public Token {
	std::string value{ "NO VALUE" };
};

struct PrimitiveValueToken : public ValueToken {
	PrimitiveType primitiveType;
};

constexpr std::string tokenToString(const Token& t)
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
	default:
		return "UNKNOWN TOKEN";
	}
}
