#pragma once

class app_manager
{
private:
	int consoleWidth;
	int consoleHeight;
	int length;
	int velocity;
	bool epilepsy;
public:
	void getArguments();
	int generateY();
	void startMove();
	app_manager(char* velocity, char* length, char* epilepsy);
	app_manager();
};

