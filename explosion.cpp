#include "explosion.h"
#include "symbol.h"
#include "winFunc.h"

#include <cstdlib>
#include <cmath>

using namespace std;

namespace {
constexpr int kFrameIntervalMs = 500; // 2 steps per second
}

explosion::explosion(int centerX, int centerY, int minRadius, int maxRadius, int maxX, int maxY, chrono::steady_clock::time_point startTime)
	: cx(centerX),
	cy(centerY),
	currentRadius(minRadius),
	maxRadius(maxRadius),
	maxX(maxX),
	maxY(maxY),
	finished(false),
	lastUpdate(startTime - chrono::milliseconds(kFrameIntervalMs)) {}

bool explosion::step(chrono::steady_clock::time_point currentT) {
	if (finished) {
		return false;
	}

	auto elapsed = chrono::duration_cast<chrono::milliseconds>(currentT - lastUpdate).count();
	if (elapsed < kFrameIntervalMs) {
		return true;
	}

	lastUpdate = currentT;

	clearPrevious();

	if (currentRadius > maxRadius) {
		finished = true;
		return false;
	}

	drawCurrent();
	currentRadius++;
	return true;
}

bool explosion::isFinished() const {
	return finished;
}

void explosion::clearPrevious() {
	if (prevPoints.empty()) {
		return;
	}
	symbol symb;
	for (const auto& p : prevPoints) {
		symb.deleteSymbol(p.first, p.second);
	}
	prevPoints.clear();
}

void explosion::drawCurrent() {
	winFunc functional;
	symbol symb;

	auto points = ringPoints(currentRadius);
	prevPoints.clear();
	prevPoints.reserve(points.size());

	for (const auto& p : points) {
		int x = p.first;
		int y = p.second;
		if (x < 0 || x > maxX || y < 0 || y > maxY) {
			continue;
		}
		prevPoints.push_back(p);
		functional.setColor(functional.generateColor(true));
		symb.printSymbol(x, y);
	}
}

ArrayList<pair<int, int>> explosion::ringPoints(int radius) const {
	ArrayList<pair<int, int>> pts;
	pts.reserve(static_cast<std::size_t>(radius * 8));
	for (int dx = -radius; dx <= radius; ++dx) {
		int dy = radius - abs(dx);
		int x1 = cx + dx;
		int y1 = cy + dy;
		int y2 = cy - dy;
		pts.push_back({ x1, y1 });
		if (dy != 0) {
			pts.push_back({ x1, y2 });
		}
	}
	return pts;
}
