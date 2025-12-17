#pragma once

#include "ArrayList.h"
#include "LinkedList.h"

class app_manager
{
private:
	int consoleWidth;
	int consoleHeight;
	int length;
	int velocity;
	int frequency;
	bool epilepsy;
	int explosionChance;
	int minRadius;
	int maxRadius;

	ArrayList<int> generateSpawnOffsets() const;
public:
	int generateY();
	void startMove();
	app_manager(char* frequency, char* velocity, char* length, char* epilepsy, char* explosionChance, char* minRadius, char* maxRadius);
	app_manager();
};
