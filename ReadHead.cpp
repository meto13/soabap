#include "ReadHead.h"

char ReadHead::peekCurrent() 
{
	if (this->indexInSource >= this->sourceView.length()) {
		return '\0';
	}
	return sourceView[indexInSource];
}

char ReadHead::peekNextOnLine() 
{
	if (peekCurrent() == '\n') {
		return '\n';
	}
	return this->sourceView[this->indexInSource + 1];
}

bool ReadHead::hasNextOnLine(char c)
{
	return peekNextOnLine() == c;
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
		advanceToEndOfLine();
	}
	this->indexInSource++;
	this->indexOnLine = 0;
	this->line++;
}

ReadHead::ReadHead(std::string_view sourceView) :
	line{startingLine},
	indexInSource{startingIndexSource}, 
	indexOnLine{startingIndexLine},
	sourceView{sourceView}
{}

ReadHeadLocation ReadHead::snapshot()
{
	return ReadHeadLocation(this->line, this->indexInSource, this->indexOnLine);
}
