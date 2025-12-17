#include "app_manager.h"
#include "myLine.h"
#include "explosion.h"
#include "winFunc.h"
#include "input_utils.h"

#ifndef define
#include <iostream>
#include <string>
#include <algorithm>
#include <stdlib.h>
#include <time.h>
#include <chrono>
#include <ncurses.h>
#include <utility>
using namespace std;
#endif // !define

int app_manager::generateY() {
	int x = rand() % (this->consoleHeight);
	return x;
}

void app_manager::startMove() {
	LinkedList<myLine*> lines;
	LinkedList<explosion> explosions;
	auto windowStart = chrono::steady_clock::now();
	ArrayList<int> spawnOffsets = generateSpawnOffsets();
	size_t nextSpawnIdx = 0;

	auto spawnLine = [&](chrono::steady_clock::time_point spawnTime) {
		myLine* line = new myLine(this->consoleWidth, generateY(), this->length, this->velocity, this->epilepsy, spawnTime);
		lines.push_back(line);
	};

	while (true) {
		auto currentT = chrono::steady_clock::now();
		auto elapsedMs = chrono::duration_cast<chrono::milliseconds>(currentT - windowStart).count();

		if (elapsedMs >= 1000) {
			while (nextSpawnIdx < spawnOffsets.size()) {
				spawnLine(currentT);
				nextSpawnIdx++;
			}
			windowStart += chrono::milliseconds(1000);
			spawnOffsets = generateSpawnOffsets();
			nextSpawnIdx = 0;
			elapsedMs = chrono::duration_cast<chrono::milliseconds>(currentT - windowStart).count();
		}

		while (nextSpawnIdx < spawnOffsets.size() && elapsedMs >= spawnOffsets[nextSpawnIdx]) {
			spawnLine(currentT);
			nextSpawnIdx++;
			currentT = chrono::steady_clock::now();
			elapsedMs = chrono::duration_cast<chrono::milliseconds>(currentT - windowStart).count();
		}

		currentT = chrono::steady_clock::now();

		for (auto it = lines.begin(); it != lines.end();) {
			myLine* line = *it;
			bool moved = false;
			bool alive = line->moveLine(currentT, moved);

			if (alive && moved) {
				if ((rand() % 1000) < this->explosionChance) {
					std::pair<int, int> head = line->getHeadPosition();
					explosions.push_back(explosion(head.first, head.second, this->minRadius, this->maxRadius, this->consoleWidth - 1, this->consoleHeight - 1, currentT));
					bool empty = line->shorten();
					if (empty) {
						delete line;
						it = lines.erase(it);
						continue;
					}
				}
			}

			if (!alive || line->isEmpty()) {
				delete line;
				it = lines.erase(it);
			}
			else {
				++it;
			}
		}

		for (auto it = explosions.begin(); it != explosions.end();) {
			bool active = (*it).step(currentT);
			if (!active && (*it).isFinished()) {
				it = explosions.erase(it);
			}
			else {
				++it;
			}
		}
	}
}

ArrayList<int> app_manager::generateSpawnOffsets() const {
	ArrayList<int> offsets;
	offsets.reserve(static_cast<std::size_t>(this->frequency));
	for (int i = 0; i < this->frequency; ++i) {
		offsets.push_back(rand() % 1000);
	}
	sort(offsets.begin(), offsets.end());
	return offsets;
}

app_manager::app_manager() {
	setlocale(0, "");
	input::RunParameters params = input::promptUserForParameters();
	this->frequency = params.frequency;
	this->velocity = params.velocity;
	this->length = params.length;
	this->epilepsy = params.epilepsy;
	this->explosionChance = params.explosionChance;
	this->minRadius = params.minRadius;
	this->maxRadius = params.maxRadius;

	winFunc functional;
	initscr();
	clear();
	refresh();
	functional.changeCursor();
	functional.setConsoleSize();
	this->consoleHeight = functional.getCsHeight();
	this->consoleWidth = functional.getCsWidth();
	startMove();
	endwin();
}

app_manager::app_manager(char* frequency, char* velocity, char* length, char* epilepsy, char* explosionChance, char* minRadius, char* maxRadius) {
	setlocale(0, "");

	input::RunParameters params;
	string errorMessage;
	vector<string> args = {
		frequency ? string(frequency) : string(),
		velocity ? string(velocity) : string(),
		length ? string(length) : string(),
		epilepsy ? string(epilepsy) : string(),
		explosionChance ? string(explosionChance) : string(),
		minRadius ? string(minRadius) : string(),
		maxRadius ? string(maxRadius) : string()
	};

	if (!input::parseCommandLineParameters(args, params, errorMessage)) {
		if (!errorMessage.empty()) {
			cout << errorMessage << endl;
		}
		params = input::promptUserForParameters();
	}

	this->frequency = params.frequency;
	this->velocity = params.velocity;
	this->length = params.length;
	this->epilepsy = params.epilepsy;
	this->explosionChance = params.explosionChance;
	this->minRadius = params.minRadius;
	this->maxRadius = params.maxRadius;

	winFunc functional;
	initscr();
    clear();
    refresh();	
	functional.changeCursor();
	functional.setConsoleSize();
	this->consoleHeight = functional.getCsHeight();
	this->consoleWidth = functional.getCsWidth();
	startMove();
	endwin();
}
