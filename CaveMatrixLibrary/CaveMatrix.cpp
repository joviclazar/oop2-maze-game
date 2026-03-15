#include "pch.h"
#include <iostream>
#include "CaveMatrix.h"
#include "Cell.h"
#include <fstream>
#include <cstdlib>
#include <ctime>
#include "Item.h"
#include <set>

// THIS MODULE CONTAINS BASIC METHODS OF CaveMatrix CLASS
// METHODS FOR PLAYER AND MINOTAUR MOVEMENT
// AND ITEM METHODS

// ALL OF THE BASIC METHODS FOR THE CaveMatrix CLASS

bool CaveMatrix::getEndCondition() {
	return this->endCondition;
}

// ALL CONSTRUCTORS

CaveMatrix::CaveMatrix() {
	this->matrix = new Cell*[11];
	for (int i = 0; i < 11; i++) {
		this->matrix[i] = new Cell[11];
		for (int j = 0; j < 11; j++) {
			if (i == 0 || j == 0 || i == 10 || j == 10) {
				this->matrix[i][j] = Cell(i, j, '#', true);
			}
			else {
				this->matrix[i][j] = Cell(i, j, 'O');
			}
		}
	}
	this->endCondition = false;
	this->height = 11;
	this->width = 11;
	this->player = Cell();
	this->minotaur = Cell();
}

CaveMatrix::CaveMatrix(const int& _height, const int& _width) {
	this->matrix = new Cell * [_height];
	for (int i = 0; i < _height; i++) {
		this->matrix[i] = new Cell[_width];
		for (int j = 0; j < _width; j++) {
			if (i == 0 || j == 0 || i == _height-1 || j == _width-1) {
				this->matrix[i][j] = Cell(i, j, '#', true);
			}
			else {
				this->matrix[i][j] = Cell(i, j, 'O');
			}
		}
	}
	this->endCondition = false;
	this->height = _height;
	this->width = _width;
	this->player = Cell();
	this->minotaur = Cell();
}

CaveMatrix::CaveMatrix(const CaveMatrix& other) {
	this->player = other.player;
	this->minotaur = other.minotaur;
	this->height = other.height;
	this->width = other.width;
	matrix = new Cell*[height];
	for (int i = 0; i < height; i++) {
		matrix[i] = new Cell[width];
		for (int j = 0; j < width; j++) {
			matrix[i][j] = other.matrix[i][j];
		}
	}
}

CaveMatrix& CaveMatrix::operator=(const CaveMatrix& other) {
	if (this != &other) {
		for (int i = 0; i < height; i++) {
			delete[] matrix[i];
		}
		delete[] matrix;

		this->player = other.player;
		this->minotaur = other.minotaur;
		this->height = other.height;
		this->width = other.width;
		matrix = new Cell * [height];
		for (int i = 0; i < height; i++) {
			matrix[i] = new Cell[width];
			for (int j = 0; j < width; j++) {
				matrix[i][j] = other.matrix[i][j];
			}
		}
	}
	return *this;
}

// FUNCTION THAT WAS LOADING CAVES FROM A .txt FILE AT THE
// BEGGINING OF THE DEVELOPMENT, WHEN CAVE GENERATION WASN'T IMPLEMENTED
void CaveMatrix::loadCave() {
	std::ifstream inputFile;
	char fileName[] = "Cave.txt";
	char* line = new char[256];
	inputFile.open(fileName);
	if (!inputFile) {
		std::cerr << "Error opening file!" << std::endl;
		return;
	}
	int i = 0;
	while (i < 10 && inputFile.getline(line, 256, '\n')) {
		for (int j = 0; j < 21; j++) {
			if (line[j] == 'R') {
				this->player = Cell(i, j, line[j]);
				this->matrix[i][j] = Cell(i, j, line[j]);
			}
			else if (line[j] == 'M') {
				this->minotaur = Cell(i, j, line[j]);
				this->matrix[i][j] = Cell(i, j, line[j]);
			}
			else if (line[j] == '.' || line[j] == '#' || line[j] == 'U' || line[j] == 'I') {
				this->matrix[i][j] = Cell(i, j, line[j]);
			}
			else {
				throw std::exception("Invalid charachter");
			}
		}
		++i;
	}
	inputFile.close();
	delete[] line;
}


std::ostream& operator<<(std::ostream& os, const CaveMatrix& cave) {
	if (!cave.hasFogOfWar()) {
		for (int i = 0; i < cave.height; i++) {
			for (int j = 0; j < cave.width; j++) {
				os << cave.matrix[i][j].getType();
			}
			os << std::endl;
		}
	}
	else {
		int playerX = cave.player.getX();
		int playerY = cave.player.getY();
		for (int i = 0; i < cave.height; i++) {
			for (int j = 0; j < cave.width; j++) {
				if (std::abs(i - playerY) <= 1 && std::abs(j - playerX) <= 1) {
					os << cave.matrix[i][j].getType();
				}
				else {
					os << "-";
				}
			}
			os << std::endl;
		}
	}
	return os;
}

// REST OF THE BASIC METHOS FOR CaveMatrix CLASS

CaveMatrix::~CaveMatrix() {
	for (int i = 0; i < height; i++) {
		delete[] matrix[i];
	}
	delete[] matrix;

	for (auto item : items) {
		delete item;
	}
	items.clear();
}

Cell& CaveMatrix::getPlayer() {
	return this->player;
}

Cell& CaveMatrix::getMinotaur() {
	return this->minotaur;
}
