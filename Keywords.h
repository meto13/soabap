#pragma once
#include "BiMap.h"
#include "TokenTypes.h"

// https://help.sap.com/doc/abapdocu_751_index_htm/7.51/en-us/abenabap_words.htm
inline BiMap<std::string, TokenType> keywordsAndTokenType = { 
	{"DATA", TokenType::kDATA},
	{"CONSTANT", TokenType::kCONSTANT},
	{"WRITE", TokenType::kWRITE},
	{"TYPE", TokenType::kTYPE}
};
