#include "app_manager.h"
#include "myLine.h"
#include "winFunc.h"
#pragma once

#ifndef define
#include <iostream>
#include <stdlib.h>
#include <Windows.h>
#include <time.h>
using namespace std;
#endif // !define

int app_manager::generateY() {
	int x = rand() % (this->consoleHeight);
	return x;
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
			cin.clear();
			cin.ignore();
		}
	}
	while (!flagLength) {
		cout << "Длина линии 1-30 (символов) ";
		int length;
		try
		{
			cin >> length;
			if (cin.fail()) {
				throw invalid_argument("Ошибка: некорректный ввод. Ожидалось целое число.");
			}
			if (length > 0 && length <= 30) {
				this->length = length;
				flagLength = true;
			}
			else {
				cout << "Ошибка: длина должна быть в диапазоне от 1 до 30.\n";
			}
		}
		catch (const invalid_argument& e)
		{
			cout << e.what() << endl;
			cin.clear();
			cin.ignore();
		}
	}
	while (!flagEpilepsy) {
		cout << "Режим эпилепсии Y/N (вкл/выкл) ";
		char epilepsy;
		try
		{
			cin >> epilepsy;
			if (cin.fail()) {
				throw invalid_argument("Ошибка: некорректный ввод. Ожидалось целое число.");
			}
			if (epilepsy == 'Y' || epilepsy == 'N') {
				epilepsy == 'Y' ? this->epilepsy = true : this->epilepsy = false;
				flagEpilepsy = true;
			}
			else {
				cout << "Ошибка: необходимо ввести букву Y/N \n";
			}
		}
		catch (const invalid_argument& e)
		{
			cout << e.what() << endl;
			cin.clear();
			cin.ignore();
		}
	}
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
	winFunc functional;
	getArguments();
	functional.cleanConsole();
	functional.changeCursor();
	functional.setConsoleSize();
	this->consoleHeight = functional.getCsHeight();
	this->consoleWidth = functional.getCsWidth();
	startMove();
}

app_manager::app_manager(char* velocity, char* length, char* epilepsy) {
	setlocale(0, "");
	char _epilepsy = epilepsy[0];
	int _velocity = atoi(velocity);
	int _length = atoi(length);
	this->velocity = _velocity;
	this->length = _length;
	winFunc functional;
	functional.setConsoleSize();
	this->consoleHeight = functional.getCsHeight();
	this->consoleWidth = functional.getCsWidth();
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
	functional.cleanConsole();
	functional.changeCursor();
	startMove();
}