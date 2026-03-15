#pragma once
#include <iostream>
#include "Cell.h"
#include <vector>
#include "Item.h"
#include <set>

class CaveMatrix {
private:
	Cell** matrix;
	bool endCondition;
	int height;
	int width;
	Cell player;
	Cell minotaur;
	std::set<Item*> items;

public:
	// METHODS FOR CAVE GENERATION
	// LOCATED IN CaveGeneration.cpp
	void generate(const int&);
	void generatePath(const int&, const int&);
	void findAvailableNeighbors(std::vector<Cell*>&, const int&, const int&);
	bool checkNeighbor(const int&, const int&, const int&, const int&);
	void fixChars();
	void placePlayer();
	void placeMinotaur();
	void placeItems(int);

	bool getEndCondition();
	CaveMatrix();
	CaveMatrix(const int&, const int&);
	CaveMatrix(const CaveMatrix&);
	CaveMatrix& operator=(const CaveMatrix&);
	void loadCave();

	// MOVEMENT METHODS
	void makeMove(const char&);
	void makeMinotaurMove();
	bool checkIfPlayerClose();

	friend std::ostream& operator<<(std::ostream&, const CaveMatrix&);
	
	~CaveMatrix();

	Cell& getPlayer();
	Cell& getMinotaur();
	friend void saveReport(Cell&, Cell&, CaveMatrix&, int);

	void enableItem();
	bool hasHammer() const;
	bool hasShield() const;
	bool hasSword() const;
	bool hasFogOfWar() const;
	void itemsRegulation();
	void refillItem(const std::string&);
	void removeItem(const std::string&);
};