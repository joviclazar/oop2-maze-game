#pragma once
#include <iostream>

class Cell {
private:
	int x;
	int y;
	char cellType;
	bool isEdge;

public:
	Cell();
	Cell(int, int, char);
	Cell(int, int, char, bool);
	char getType();
	int getX() const;
	int getY() const;
	bool getEdge();
	void setX(const int&);
	void setY(const int&);
	Cell& operator=(const Cell&);
	Cell& operator=(const char&);
};