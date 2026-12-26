#pragma once
#include "Tokenizer.h"

enum class TokenType {
	period, // .
	open_r_para, // (
	closed_r_para, // ) 
	obj_access, // ->
	class_access, // =>
	string_literal, // `
	fixed_length_char_literal, // '
	equal_sign, // =
	unequal_sign, // <>
	exl_sign, // !
	comment_star, // *
	comment_quote, // "
	template_string_literal, // |
	open_c_para, // {
	closed_c_para, // }
	member_access, // -
	whitespace,
	double_hash_pragma, // ##

	identifier,

	// Math
	mPLUS,
	mMINUS,
	mMULTIPLICATION,
	mDIVISION,

	// Types (prefix letter "t")
	tPrimNumeric,
	tPrimChar,
	tPrimHexa,

	// Control-flow (start with letter "c")
	cIF, cENDIF, cELSEIF,
	cDO, cENDDO,
	cLOOP, cENDLOOP,
	cWHILE, cENDWHILE,

	// Boolean things ("b")
	bAND, bOR, bNOT,

	// "Main"-Keywords (start with the letter "k"). Main-keywords are the ones
	// that are the first to be written. E.g. "DATA" is a main-keyword while something
	// like "TYPE" might not (since, in this case, "TYPE" is written after "DATA").
	// Right now (7th December 2026) the focus is on keywords that are actually used in modern ABAP.
	// So stuff like "MOVE" is not at the top of the priority list
	// im just random stuff that comes into my head
	kDATA, 
	kFIELD_SYMBOL, 
	kCONSTANT, 
	kCLASS, kENDCLASS,
	kFUNC, kENDFUNC,
	kFORM, kENDFORM,
	kMETHOD, kENDMETHOD,
	kMETHODS, // used in class definitions for method definitions
	kIMPORTING, kEXPORTING, kCHANGING, kTABLES, kRETURNING, kUSING, kRAISING, kEXCEPTION,
	kCALL, 
	kADD,
	kWRITE,
	kTYPE,

	uninitialized_token, // used as a default value
	eof // end of file
};


