#pragma once

class app_manager
{
private:
	int consoleWidth;
	int consoleHeight;
	int length;
	int velocity;
	int frequency;
	bool epilepsy;
public:
	void getArguments();
	int generateY();
	void startMove();
	int generateTime();
	app_manager(char* velocity, char* length, char* epilepsy, char* frequency);
	app_manager();
};

