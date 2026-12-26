#include "ReadHead.h"

char ReadHead::peekCurrent() 
{
	if (this->indexInSource >= this->sourceView.length()) {
		return '\0';
	}
	return sourceView[indexInSource];
}

bool ReadHead::advanceOnLine()
{
	if (peekCurrent() == '\n') {
		return false;
	}
	else {
		indexInSource++;
		indexOnLine++;
		if (peekCurrent() == '\n') return false; else return true;
	}
}

void ReadHead::advanceToEndOfLine()
{
	while (advanceOnLine());
}

void ReadHead::jumpBeginningNextLine()
{
	// if this isnt called when looking at a new-line, then advance to the end of the line
	// before advancing the line to make sure indexInSource is properly set
	if (peekCurrent() != '\n') {
		advanceOnLine();
	}
	this->indexInSource++;
	this->indexOnLine = 0;
	this->line++;
}

ReadHead ReadHead::snapshot()
{
	return ReadHead(this->line, this->indexInSource, this->indexOnLine);
}
