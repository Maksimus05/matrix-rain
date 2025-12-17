#include "app_manager.h"
#include "myLine.h"
#include "winFunc.h"

#ifndef define
#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <chrono>
#include <vector>
#include <ncurses.h>
using namespace std;
#endif // !define

int app_manager::generateY() {
	int x = rand() % (this->consoleHeight);
	return x;
}

int app_manager::generateTime() {
	return rand() % 1000;
}

void app_manager::getArguments() {
	bool flagVel = false;
	bool flagLength = false;
	bool flagEpilepsy = false;
	winFunc functional;
	echo();
	
	while (!flagVel) {
		functional.cleanConsole();
		cout << "Введите скорость 1-30 (символы в секунду) ";
		int velocity;
		try {
			cin >> velocity;
			if (cin.fail()) {
				throw invalid_argument("Ошибка: некорректный ввод. Попробуйте ввести число.");
			}
			if (velocity > 0 && velocity <= 30) {
				this->velocity = velocity;
				flagVel = true;
			}
			else {
				cout << "Ошибка: значение должно быть в диапазоне от 1 до 30.\n";
			}
		}
		catch (const invalid_argument& e) {
			cout << e.what() << endl;
			cin.clear();
			cin.ignore();
		}
	}
	while (!flagLength) {
		cout << "Введите длину 1-30 (символов) ";
		int length;
		try
		{
			cin >> length;
			if (cin.fail()) {
				throw invalid_argument("Ошибка: некорректный ввод. Попробуйте ввести число.");
			}
			if (length > 0 && length <= 30) {
				this->length = length;
				flagLength = true;
			}
			else {
				cout << "Ошибка: значение должно быть в диапазоне от 1 до 30.\n";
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
		cout << "Включить эпилепсию Y/N (Да/Нет) ";
		char epilepsy;
		try
		{
			cin >> epilepsy;
			if (cin.fail()) {
				throw invalid_argument("Ошибка: некорректный ввод. Попробуйте ввести символ.");
			}
			if (epilepsy == 'Y' || epilepsy == 'N') {
				epilepsy == 'Y' ? this->epilepsy = true : this->epilepsy = false;
				flagEpilepsy = true;
			}
			else {
				cout << "Ошибка: допустимы только символы Y/N \n";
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
	vector<myLine*> linesVect;
	auto startT = chrono::steady_clock::now();
	auto lastSpawnTime = startT;

	while (true) {
		auto currentT = chrono::steady_clock::now();
		
		// Создаем новую линию каждую секунду
		auto timeSinceLastSpawn = chrono::duration_cast<chrono::milliseconds>(currentT - lastSpawnTime);
		if (timeSinceLastSpawn.count() >= 1000) {
			myLine* line = new myLine(this->consoleWidth, generateY(), this->length, this->velocity, this->epilepsy, currentT);
			linesVect.push_back(line);
			lastSpawnTime = currentT;
		}
		
		// Обновляем все линии
		for (size_t i = 0; i < linesVect.size();) {
			bool flag = linesVect[i]->moveLine(currentT);
			if (flag == false) {
				delete linesVect[i];
				linesVect.erase(linesVect.begin() + i);
			}
			else {
				i++;
			}
		}
	}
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
	this->epilepsy = (_epilepsy == 'Y');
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