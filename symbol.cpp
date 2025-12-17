#include "symbol.h"

#include "winFunc.h"

#include <ncurses.h>
#include <cstdlib>

void symbol::printSymbol(int X, int Y) {
	winFunc functional;
	char symb = static_cast<char>((std::rand() % 94) + 33);
	functional.GotoXY(X, Y);
	addch(symb);
	refresh();
}

void symbol::deleteSymbol(int X, int Y) {
	winFunc functional;
	functional.GotoXY(X, Y);
	addch(' ');
	refresh();
}