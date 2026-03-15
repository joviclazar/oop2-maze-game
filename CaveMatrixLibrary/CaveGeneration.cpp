#include "pch.h"
#include <iostream>
#include "CaveMatrix.h"
#include "Cell.h"
#include <cstdlib>
#include <ctime>
#include <vector>
#include <stack>
#include <utility>
#include <algorithm>

// ALL FUNCTIONS FOR GENERATING MAZE

// BASIC FUNCTION THAT CALLS ALL OTHER FUNCTIONS FOR GENERATING MAZE
void CaveMatrix::generate(const int& numberOfItems) {
	srand(time(0));
	int i = rand() % (this->height - 1) + 1;
	int j = rand() % (this->width - 1) + 1;
	this->generatePath(i, j);
	this->fixChars();
	this->placePlayer();
	this->placeMinotaur();
	this->placeItems(numberOfItems);
}

// MAIN FUNCTION FOR PATH GENERATION
void CaveMatrix::generatePath(const int& startI, const int& startJ) {
	std::stack<std::pair<int, int>> stack; // STACK SO WE CAN REPLICATE RECURSION BEHAVIOR
	stack.push(std::make_pair(startI, startJ)); // PUSHING THE FIRST COORDINATES AS STARTING POINT

	while (!stack.empty()) {
		std::pair<int, int> current = stack.top();
		stack.pop();
		int i = current.first;
		int j = current.second;

		this->matrix[i][j] = 'o'; // MARKING CURRENT FIELD AS NEW PASSAGE

		std::vector<Cell*> neighbors;
		this->findAvailableNeighbors(neighbors, i, j);

		// NEED TO SHUFFLE THE NEIGHBORS BECAUSE FUNCTION findAvailableNeighbors
		// ALWAYS SURROUNDING FIELDS IN SAME ORDER
		// WITHOUT THIS, ALL PASSAGES WOULD BE ORIENTED IN SAME DIRECTION
		std::random_shuffle(neighbors.begin(), neighbors.end());

		for (int k = 0; k < neighbors.size(); ++k) {
			int ni = neighbors[k]->getY();
			int nj = neighbors[k]->getX();

			if (this->checkNeighbor(ni, nj, i, j)) {
				stack.push(std::make_pair(i, j));
				stack.push(std::make_pair(ni, nj));
				break;
			}
		}
	}
}
// OLD FUNCTION THAT WAS USED FOR RECURSIVE BACKTRACKING
// THAT HAD A PROBLEM WITH STACK OVERFLOW FOR MAZES
// BIGGER THEN 60X60
// 
//void CaveMatrix::generatePath(const int& i, const int& j) {
//	this->matrix[i][j] = 'o';
//	std::vector<Cell*> neighbors;
//	this->findAvailableNeighbors(neighbors, i, j);
//	while (true) {
//		if (neighbors.empty()) {
//			return;
//		}
//		else {
//			int randomMove = rand() % neighbors.size();
//			if (this->checkNeighbor(neighbors[randomMove]->getY(), neighbors[randomMove]->getX(), i, j)) {
//				this->generatePath(neighbors[randomMove]->getY(), neighbors[randomMove]->getX());
//				neighbors.erase(neighbors.begin() + randomMove);
//			}
//			else {
//				neighbors.erase(neighbors.begin() + randomMove);
//			}
//		}
//	}
//}

// FUNCTION THAT CHECKS IF ANY OF 4 SURROUNDING FIELDS ARE USABLE AS PATH
// 'O' FIELD ARE ONLY VIABLE
void CaveMatrix::findAvailableNeighbors(std::vector<Cell*>& neighbors, const int& i, const int& j) {
	if (this->matrix[i][j-1].getType() != '#' && this->matrix[i][j-1].getType() != 'o') {
		neighbors.push_back(&this->matrix[i][j - 1]);
	}
	if (this->matrix[i][j+1].getType() != '#' && this->matrix[i][j+1].getType() != 'o') {
		neighbors.push_back(&this->matrix[i][j + 1]);
	}
	if (this->matrix[i-1][j].getType() != '#' && this->matrix[i-1][j].getType() != 'o') {
		neighbors.push_back(&this->matrix[i - 1][j]);
	}
	if (this->matrix[i+1][j].getType() != '#' && this->matrix[i+1][j].getType() != 'o') {
		neighbors.push_back(&this->matrix[i + 1][j]);
	}
}
// FUNCTION THAT CHECKS IF SURROUNDING 8 FIELDS ARE ALREADY SEEN OR NOT
// THE FIELD THAT THE FUNCTION IS CALLED BY DOES NOT COUNT
bool CaveMatrix::checkNeighbor(const int& i, const int& j, const int& oldi, const int& oldj) {
	if (this->matrix[i][j-1].getType() == 'o') {
		if (i != oldi && j - 1 != oldj) {
			return false;
		}
	}
	if (this->matrix[i][j+1].getType() == 'o') {
		if (i != oldi && j + 1 != oldj) {
			return false;
		}
	}
	if (this->matrix[i-1][j].getType() == 'o') {
		if (i - 1 != oldi && j != oldj) {
			return false;
		}
	}
	if (this->matrix[i+1][j].getType() == 'o') {
		if (i + 1 != oldi && j != oldj) {
			return false;
		}
	}
	if (this->matrix[i-1][j-1].getType() == 'o') {
		if (i - 1 != oldi && j - 1 != oldj) {
			return false;
		}
	}
	if (this->matrix[i-1][j+1].getType() == 'o') {
		if (i - 1 != oldi && j + 1 != oldj) {
			return false;
		}
	}
	if (this->matrix[i+1][j-1].getType() == 'o') {
		if (i + 1 != oldi && j - 1 != oldj) {
			return false;
		}
	}
	if (this->matrix[i+1][j+1].getType() == 'o') {
		if (i + 1 != oldi && j + 1 != oldj) {
			return false;
		}
	}
	return true;
}

// WHEN MAZE OBJECT IS CREATED, ALL INNER FIELDS ARE 'O'
// AND WHEN GENERATING PATHS AND WALLS, PATHS ARE MARKED
// AS 'o', THAT'S WHY THIS FUNCTION IS FIXING IT
void CaveMatrix::fixChars() {
	for (int i = 0; i < this->height; i++) {
		for (int j = 0; j < this->width; j++) {
			if (this->matrix[i][j].getType() == 'O') {
				this->matrix[i][j] = '#';
			}
			else if (this->matrix[i][j].getType() == 'o') {
				this->matrix[i][j] = '.';
			}
		}
	}
}

// FUNCTION THAT JUST TRIES TO PLACE PLAYER
// ON FIRST PLAYABLE ROW OF MAZE, UNTIL IT FINDS CLEAR FIELD
void CaveMatrix::placePlayer() {
	int randomX;
	while (true) {
		randomX = rand() % this->width;
		if (this->matrix[1][randomX].getType() != '#') {
			break;
		}
	}
	this->player.setY(1);
	this->player.setX(randomX);
	this->matrix[1][randomX] = 'R';
	this->matrix[0][randomX] = 'U';
}

// FUNCTION THAT JUST TRIES TO PLACE MINOTAUR
// ON LAST PLAYABLE ROW OF MAZE, UNTIL IT FINDS CLEAR FIELD
void CaveMatrix::placeMinotaur() {
	int randomX;
	while (true) {
		randomX = rand() % this->width;
		if (this->matrix[this->height - 2][randomX].getType() != '#') {
			break;
		}
	}
	this->minotaur.setY(this->height - 2);
	this->minotaur.setX(randomX);
	this->matrix[this->height - 2][randomX] = 'M';
	this->matrix[this->height - 1][randomX] = 'I';
}

// FUNCTION THAT RANDOMLY PLACES ITEMS THROUGHT MAZE
void CaveMatrix::placeItems(int numberOfItems) {
	srand(time(0));
	int i;
	int j;
	int maxNumOfItems = (this->width * this->height) / 10;
	if (numberOfItems > maxNumOfItems) { // CHECKING IF PROVIDED ITEM COUNT IS TOO HIGH
		std::cout << "Because " << numberOfItems << " items is too high for maze of this size" << std::endl;
		std::cout << "number of items is lowered to " << maxNumOfItems  << std::endl;
		numberOfItems = maxNumOfItems;
	}
	while (numberOfItems != 0) {
		// std::cout << "Postavljen item" << std::endl;
		i = rand() % (this->height - 2) + 1;
		j = rand() % (this->width - 2) + 1;
		if (this->matrix[i][j].getType() == '.') {
			this->matrix[i][j] = 'P';
			numberOfItems -= 1;
		}
	}
}
