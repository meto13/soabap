#pragma once
#include "BiMap.h"

#include "TokenTypes.h"

constexpr BiMap<std::string, TokenType> keywordsAndTokenType = { {
		"DATA", TokenType::kDATA,
		"CONSTANT", TokenType::kCONSTANT,
		"WRITE", TokenType::kWRITE,
		"TYPE", TokenType::kTYPE
} };
