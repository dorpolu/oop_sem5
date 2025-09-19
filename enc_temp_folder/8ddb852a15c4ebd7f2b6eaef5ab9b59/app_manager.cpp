#include "app_manager.h"
#include "myLine.h"
#include "winFunc.h"
#include <stdexcept>
#include <limits>
#pragma once

#ifndef define
#include <iostream>
#include <stdlib.h>
#include <Windows.h>
#include <time.h>
using namespace std;
#endif // !define



void app_manager::setConsoleSize() {
	CONSOLE_SCREEN_BUFFER_INFO csbi;

	HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
	GetConsoleScreenBufferInfo(hStdOut, &csbi);
	this->consoleWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
	this->consoleHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
}

int app_manager::generateY() {
	int x = rand() % (this->consoleHeight);
	return x;
}

bool app_manager::changeCursor() {
		CONSOLE_CURSOR_INFO cci;
		HANDLE hStdOut;
		hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
		if (hStdOut == INVALID_HANDLE_VALUE)
			return FALSE;
		if (!GetConsoleCursorInfo(hStdOut, &cci))
			return FALSE;
		cci.bVisible = false;
		if (!SetConsoleCursorInfo(hStdOut, &cci))
			return FALSE;
		return TRUE;
}

void app_manager::getArguments() {
	bool flagVel = false;
	bool flagLength = false;
	bool flagEpilepsy = false;
	while (!flagVel) {
		cout << "Скорость линии 1-30 (символов в секунду) ";
		int velocity;
		try {
			cin >> velocity;
			if (cin.fail()) {
				throw invalid_argument("Ошибка: некорректный ввод. Ожидалось целое число.");
			}
			if (velocity > 0 && velocity <= 30) {
				this->velocity = velocity;
				flagVel = true;
			}
			else {
				cout << "Ошибка: скорость должна быть в диапазоне от 1 до 30.\n";
			}
		}
		catch (const invalid_argument& e) {
			cout << e.what() << endl;
			cin.clear(); // Сбрасываем флаг ошибки
			cin.ignore(); // Очищаем буфер
		}
	}
	while (!flagLength) {
		cout << "Длина линии 1-30 (символов) ";
		int length;
		cin >> length;
		if (length > 0 && length <= 30) {
			this->length = length;
			flagLength = true;
		}
	}
	while (!flagEpilepsy) {
		cout << "Режим эпилепсии Y/N (вкл/выкл) ";
		try
		{
			char epilepsy;
			cin >> epilepsy;
			if (epilepsy == 'Y' || epilepsy == 'N') {
				epilepsy == 'Y' ? this->epilepsy = true : this->epilepsy = false;
				flagEpilepsy = true;
			}
		}
		catch (const std::exception&)
		{
			char epilepsy = 'O';
			flagEpilepsy = false;
		}
	}
}

void app_manager::cleanConsole() {
	COORD topLeft = { 0, 0 };
	HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO screen;
	DWORD written;

	GetConsoleScreenBufferInfo(console, &screen);
	FillConsoleOutputCharacterA(
		console, ' ', screen.dwSize.X * screen.dwSize.Y, topLeft, &written
	);
	FillConsoleOutputAttribute(
		console, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE,
		screen.dwSize.X * screen.dwSize.Y, topLeft, &written
	);
	SetConsoleCursorPosition(console, topLeft);
}

void app_manager::startMove() {
	bool flag = true;
	while (flag) {
		myLine line(this->consoleWidth, generateY(), this->length, this->velocity, this->epilepsy);
		flag = line.moveLine();
	};
}

app_manager::app_manager() {
	setlocale(0, "");
	setConsoleSize();
	getArguments();
	cleanConsole();
	changeCursor();
	startMove();
}

app_manager::app_manager(char* velocity, char* length, char* epilepsy) {
	setlocale(0, "");
	char _epilepsy = epilepsy[0];
	int _velocity = atoi(velocity);
	int _length = atoi(length);
	this->velocity = _velocity;
	this->length = _length;
	setConsoleSize();
	try
	{
		if (_velocity > 30 || _velocity < 1 || _length < 1 || _length > 30 || (_epilepsy != 'Y' && _epilepsy != 'N')) {
			getArguments();
		}
	}
	catch (const std::exception&)
	{
		getArguments();
	}
	cleanConsole();
	changeCursor();
	startMove();
}