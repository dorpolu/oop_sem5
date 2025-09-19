#include "symbol.h"
#pragma once

#ifndef define
#include "winFunc.h"
#include <iostream>
#include <stdlib.h>
#include <Windows.h>
#include <time.h>
#endif // !define

void symbol::printSymbol(int X, int Y) {
	winFunc functional;
	char symb = rand() % 94 + 33;
	functional.GotoXY(X, Y);
	putc(symb, stdout);
}

void symbol::deleteSymbol(int X, int Y) {
	winFunc functional;
	functional.GotoXY(X, Y);
	putc(' ', stdout);
}