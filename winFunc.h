#pragma once

class winFunc
{
private:
	int csWidth;
	int csHeight;

public:
	struct cs {
		int width;
		int height;
	};

	winFunc();
	void setConsoleSize();
	bool changeCursor();
	void cleanConsole();
	void GotoXY(int X, int Y);
	int generateColor(bool epilepsy);
	void setColor(int colour);
	int getCsWidth();
	int getCsHeight();
	~winFunc();
};