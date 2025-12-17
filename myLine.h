#ifndef define
#include <chrono>
#endif // !define


#pragma once
using namespace std;

class myLine
{
private:
	int length;
	double velocity;
	int positionX;
	int positionY;
	int csWidth;
	bool epilepsy;
	int colour;
	chrono::steady_clock::time_point moveTime;
	chrono::steady_clock::time_point spawnTime;
	chrono::steady_clock::time_point lastColorChangeTime;
private:
	void redrawAllSymbols();
public:
	bool moveLine(chrono::steady_clock::time_point currentT);
	myLine(int width, int positionY, int length, double velocity, bool epilepsy, chrono::steady_clock::time_point spawnTime);
};