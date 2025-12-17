#pragma once

#include <chrono>
#include <utility>
#include "ArrayList.h"

class explosion {
public:
	explosion(int centerX, int centerY, int minRadius, int maxRadius, int maxX, int maxY, std::chrono::steady_clock::time_point startTime);

	bool step(std::chrono::steady_clock::time_point currentT);
	bool isFinished() const;

private:
	int cx;
	int cy;
	int currentRadius;
	int maxRadius;
	int maxX;
	int maxY;
	bool finished;
	std::chrono::steady_clock::time_point lastUpdate;
	ArrayList<std::pair<int, int>> prevPoints;

	void clearPrevious();
	void drawCurrent();
	ArrayList<std::pair<int, int>> ringPoints(int radius) const;
};
