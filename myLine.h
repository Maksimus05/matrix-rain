#ifndef define
#include <chrono>
#include <utility>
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
private:
	void redrawAllSymbols();
public:
	bool moveLine(chrono::steady_clock::time_point currentT, bool& moved);
	bool shorten();
	std::pair<int, int> getHeadPosition() const;
	bool isEmpty() const;
	myLine(int width, int positionY, int length, double velocity, bool epilepsy, chrono::steady_clock::time_point spawnTime);
};
