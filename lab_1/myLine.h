#pragma once

class myLine
{
private:
	int length;
	double velocity;
	int positionX;
	int positionY;
	int csWidth;
public:
	bool moveLine();
	myLine(int width, int positionY, int length, double velocity, bool epilepsy);
};