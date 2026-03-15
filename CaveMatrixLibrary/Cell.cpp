#include "pch.h"
#include <iostream>
#include "Cell.h"

// STANDARD METHODS FOR A CLASS IN C++
// SETTERS, GETTERS AND CONSTRUCTORS

Cell::Cell() : x(0), y(0), cellType(' '), isEdge(false) {}

Cell::Cell(int _y, int _x, char _cellType) {
	this->cellType = _cellType;
	this->x = _x;
	this->y = _y;
	this->isEdge = false;
}

Cell::Cell(int _y, int _x, char _cellType, bool _isEdge = false) {
	this->cellType = _cellType;
	this->x = _x;
	this->y = _y;
	this->isEdge = _isEdge;
}

char Cell::getType() {
	return this->cellType;
}

int Cell::getX() const {
	return this->x;
}

int Cell::getY() const {
	return this->y;
}

bool Cell::getEdge() {
	return this->isEdge;
}

void Cell::setX(const int& _x) {
	this->x = _x;
}

void Cell::setY(const int& _y) {
	this->y = _y;
}

Cell& Cell::operator=(const Cell& cel) {
	this->x = cel.x;
	this->y = cel.y;
	this->cellType = cel.cellType;
	this->isEdge = cel.isEdge;
	return *this;
}

Cell& Cell::operator=(const char& c) {
	this->cellType = c;
	return *this;
}