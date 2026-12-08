#pragma once
#include <variant>
// source: https://help.sap.com/doc/43e4215eb12c497daaa58382a0411b17/7.51.4/en-US/0a9f4339e7ab40f280c00faf062db8be.html

enum PrimitiveType {
	// Numeric
	integer,		  // I
	floating,		  // F
	packed,			  // P

	// Character
	textField,		  // C
	dateField,		  // D
	numericTextField, // N
	timeField,		  // T

	// Hexedecimal
	hexadecimalField  // X
};

