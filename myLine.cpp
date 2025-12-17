#include "myLine.h"
#include "symbol.h"

#ifndef define
#include <chrono>
#include "winFunc.h"
#include <iostream>
#include <stdlib.h>
#include <time.h>
#endif // !1

void myLine::redrawAllSymbols() {
	winFunc functional;
	symbol symb;
	
	// Перерисовываем все видимые символы линии новым цветом
	// Линия идет от positionX до positionX + length - 1
	int startX = positionX;
	int endX = positionX + length;
	
	// Ограничиваем границы видимой области экрана
	if (startX < 0) startX = 0;
	if (endX > csWidth + 1) endX = csWidth + 1;
	
	// Перерисовываем каждый символ линии
	for (int x = startX; x < endX; x++) {
		if (x >= 0 && x <= csWidth) {
			functional.setColor(this->colour);
			symb.printSymbol(x, positionY);
		}
	}
}

bool myLine::moveLine(chrono::steady_clock::time_point currentT) {
	symbol symb;
	
	// Проверяем, нужно ли менять цвет в режиме эпилепсии (каждые 300-500 мс)
	if (epilepsy) {
		auto colorTimeDiff = chrono::duration_cast<chrono::milliseconds>(currentT - this->lastColorChangeTime);
		if (colorTimeDiff.count() >= 400) { // Меняем цвет каждые 400 мс
			winFunc functional;
			this->colour = functional.generateColor(true);
			this->lastColorChangeTime = currentT;
			// Перерисовываем все символы линии новым цветом
			redrawAllSymbols();
		}
	}
	
	auto timeDiff = chrono::duration_cast<chrono::milliseconds>(currentT - this->moveTime);
	if (timeDiff.count() < (this->velocity)) {
		return true;
	}
	else {
		winFunc functional;
		this->moveTime = currentT;
		if (positionX > csWidth - length) {
			functional.setColor(this->colour);
			symb.printSymbol(positionX, positionY);
			positionX--;
			return true;
		}
		if (positionX >= 0) {
			symb.deleteSymbol(positionX + length, positionY);
			functional.setColor(this->colour);
			symb.printSymbol(positionX, positionY);
			positionX--;
			return true;
		}
		if (positionX + length + 1 != 0) {
			symb.deleteSymbol(positionX + length, positionY);
			positionX--;
			return true;
		}
		if (positionX + length + 1 == 0) {
			return false;
		}
		return false;
	}
}



myLine::myLine(int width, int positionY, int length, double velocity, bool epilepsy, chrono::steady_clock::time_point spawnTime) {
	winFunc functional;
	this->csWidth = width - 1;
	this->positionX = width - 1;
	this->positionY = positionY;
	this->length = length;
	this->velocity = 1000 / velocity;
	this->spawnTime = spawnTime;
	this->epilepsy = epilepsy;
	this->colour = functional.generateColor(this->epilepsy);
	this->moveTime = spawnTime - chrono::milliseconds(static_cast<int>(this->velocity));
	this->lastColorChangeTime = spawnTime;
}