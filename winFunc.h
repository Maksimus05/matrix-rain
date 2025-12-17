#pragma once

class winFunc
{
private:
    int csWidth;
    int csHeight;

public:
    winFunc();
    void setConsoleSize();
    bool changeCursor();
    void clearConsole();
    void GotoXY(int X, int Y);
    int generateColor(bool epilepsy);
    void setColor(int colour);
    int getCsWidth();
    int getCsHeight();
    ~winFunc();
};
