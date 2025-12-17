#include "winFunc.h"

#include <ncurses.h>
#include <cstdlib>
#include <ctime>
#include <iostream> // для метода clearConsole

namespace {
bool g_cursesInitialised = false;
constexpr short kColorOptions[] = {
	COLOR_GREEN,
	COLOR_CYAN,
	COLOR_WHITE,
	COLOR_MAGENTA,
	COLOR_RED,
	COLOR_YELLOW,
	COLOR_BLUE
};
constexpr int kColorCount = sizeof(kColorOptions) / sizeof(kColorOptions[0]);
constexpr int kDefaultColorPair = 1;

void ensureCurses() {
	if (g_cursesInitialised) {
		return;
	}

	initscr();

	if (has_colors()) {
		start_color();
#ifdef NCURSES_VERSION
		use_default_colors();
#endif
		for (int i = 0; i < kColorCount; ++i) {
			init_pair(i + 1, kColorOptions[i], -1);
		}
	}

	std::srand(static_cast<unsigned>(std::time(nullptr)));
	g_cursesInitialised = true;

	std::atexit([]() {
		curs_set(1);
		endwin();
	});
}
} // namespace

winFunc::winFunc() {
	ensureCurses();
}

void winFunc::setConsoleSize() {
	ensureCurses();
	getmaxyx(stdscr, this->csHeight, this->csWidth);
}

int winFunc::getCsWidth() {
	return this->csWidth;
}

int winFunc::getCsHeight() {
	return this->csHeight;
}

bool winFunc::changeCursor() {
	ensureCurses();
	return curs_set(0) != ERR;
}

void winFunc::GotoXY(int x, int y) {
	ensureCurses();
	move(y, x);
}

int winFunc::generateColor(bool epilepsy) {
	ensureCurses();
	if (!has_colors()) {
		return 0;
	}

	if (epilepsy) {
		return (std::rand() % kColorCount) + 1;
	}

	return kDefaultColorPair;
}

void winFunc::setColor(int colour) {
	ensureCurses();
	if (!has_colors()) {
		return;
	}
	attron(COLOR_PAIR(colour));
}

void winFunc::clearConsole() {
	for (int i = 0; i < 100; ++i) {
		std::cout << "\n";
	}
	std::cout << std::flush;
}

winFunc::~winFunc() = default;
