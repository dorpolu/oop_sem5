#include "myLine.h"
#include "symbol.h"

#ifndef define
#include "winFunc.h"
#include <iostream>
#include <stdlib.h>
#include <Windows.h>
#include <time.h>
#endif // !1


#pragma once

bool myLine::moveLine() {
	symbol symb;
	while (positionX > csWidth - length) {
		symb.printSymbol(positionX, positionY);
		positionX--;
		Sleep(velocity);
	}
	while (positionX >= 0) {
		symb.deleteSymbol(positionX + length, positionY);
		symb.printSymbol(positionX, positionY);
		positionX--;
		Sleep(velocity);
	}
	while (positionX + length + 1 != 0) {
		symb.deleteSymbol(positionX + length, positionY);
		positionX--;
		Sleep(velocity);
	}
	return true;
}



myLine::myLine(int width, int positionY, int length, double velocity, bool epilepsy) {
	this->csWidth = width - 1;
	this->positionX = width - 1;
	this->positionY = positionY;
	this->length = length;
	this->velocity = 1000 / velocity;
	winFunc functional;
	functional.setColor(epilepsy);
}