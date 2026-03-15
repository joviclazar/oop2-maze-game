#include "pch.h"
#include <iostream>
#include "CaveMatrix.h"
#include "Cell.h"
#include "Item.h"

// FUNCTION FOR THE PLAYER MOVEMENT AND HIS INTERACTION WITH MINOTAUR

void CaveMatrix::makeMove(const char& move) {
	int posX = this->player.getX();
	int posY = this->player.getY();
	if (move == 'w') {
		posY -= 1;
	}
	else if (move == 's') {
		posY += 1;
	}
	else if (move == 'a') {
		posX -= 1;
	}
	else if (move == 'd') {
		posX += 1;
	}
	else {
		std::cout << "That's not a valid input for move! Try again." << std::endl;
		return;
	}
	if (this->matrix[posY][posX].getType() == '.') {
		this->matrix[this->player.getY()][this->player.getX()] = '.';
		this->matrix[posY][posX] = 'R';
		this->player.setX(posX);
		this->player.setY(posY);
	}
	else if (this->matrix[posY][posX].getType() == 'P') {
		this->enableItem();
		this->matrix[this->player.getY()][this->player.getX()] = '.';
		this->matrix[posY][posX] = 'R';
		this->player.setX(posX);
		this->player.setY(posY);
	}
	else if (this->matrix[posY][posX].getType() == '#') {
		if (!this->matrix[posY][posX].getEdge()) {
			if (this->hasHammer()) {
				this->matrix[posY][posX] = 'R';
				this->matrix[this->player.getY()][this->player.getX()] = '.';
				this->player.setX(posX);
				this->player.setY(posY);
				std::cout << "You have successfully broken a wall with your hammer!" << std::endl;
			}
			else {
				std::cout << "You can't brake the wall without hammer!" << std::endl;
			}
		}
		else {
			std::cout << "You can't jump over the outside wall!" << std::endl;
		}
	}
	else if (this->matrix[posY][posX].getType() == 'I') {
		this->matrix[this->player.getY()][this->player.getX()] = '.';
		this->player.setX(0); // SETTING COORDINATES OF PLAYER TO 0, 0 SO IN REPORT
		this->player.setY(0); // WE KNOW THAT PLAYER WON
		this->endCondition = true;
		std::cout << "Congratulations!" << std::endl << "You won the game!" << std::endl;
	}
	else if (this->matrix[posY][posX].getType() == 'M') {
		if (this->hasSword()) {
			this->matrix[this->player.getY()][this->player.getX()] = '.';
			this->player.setX(posX);
			this->player.setY(posY);
			this->matrix[this->minotaur.getY()][this->minotaur.getX()] = 'R';
			this->minotaur.setX(-1); // SETTING COORDINATES OF MINOTAUR TO -1, -1 SO IN REPORT
			this->minotaur.setY(-1); // WE KNOW THAT PLAYER KILLED MINOTAUR
			std::cout << "You killed a Minotaur with your sword!" << std::endl;
			std::cout << "Now you can safely go to exit." << std::endl;
			return;
		}
		else if (this->hasShield()) {
			std::cout << "You jumped on Minotaur without sword, but you had shield!" << std::endl;
			return;
		}
		else {
			this->matrix[this->player.getY()][this->player.getX()] = '.';
			this->player.setX(-1); // SETTING COORDINATES OF PLAYER TO -1, -1 SO WE KNOW
			this->player.setY(-1); // IN REPORT THAT PLAYER DIED
			this->endCondition = true;
			std::cout << "You commited suicide :(" << std::endl;
			return;
		}
	}
	if (this->minotaur.getX() != -1 && this->minotaur.getY() != -1) {
		this->makeMinotaurMove();
	}
}
// CHECKING IF PLAYER IS NEXT TO MINOTAUR, SO MINOTAUR CAN JUMP ON HIM
bool CaveMatrix::checkIfPlayerClose() {
	if (this->minotaur.getX() == this->player.getX() && this->minotaur.getY() - 1 == this->player.getY()) {
		return true;
	}
	else if (this->minotaur.getX() == this->player.getX() && this->minotaur.getY() + 1 == this->player.getY()) {
		return true;
	}
	else if (this->minotaur.getY() == this->player.getY() && this->minotaur.getX() - 1 == this->player.getX()) {
		return true;
	}
	else if (this->minotaur.getY() == this->player.getY() && this->minotaur.getX() + 1 == this->player.getX()) {
		return true;
	}
	return false;
}

void CaveMatrix::makeMinotaurMove() {
	srand(time(0));
	bool playerClose = this->checkIfPlayerClose();

	if (playerClose) {
		// CHECKING IF PLAYER HAS SHIELD
		if (this->hasShield()) {
			std::cout << "Minotaur tried to kill you, but you had a shield!" << std::endl;
			std::cout << "You shield is now broken, be aware!" << std::endl;
			this->removeItem("Shield");
			return;
		}
		this->matrix[this->player.getY()][this->player.getX()] = 'M';
		this->matrix[this->minotaur.getY()][this->minotaur.getX()] = '.';
		this->minotaur.setX(this->player.getX());
		this->minotaur.setY(this->player.getY());
		this->player.setX(-1); // SETTING COORDINATES OF PLAYER TO -1, -1 SO WE KNOW
		this->player.setY(-1); // IN REPORT THAT PLAYER DIED
		this->endCondition = true;
		std::cout << *this << std::endl;
		std::cout << "Minotaur killed you! You lost!" << std::endl;
		return;
	}
	int randomMove;
	while (true) {
		randomMove = rand() % 4; // 0 DOWN, 1 UP, 2 LEFT, 3 RIGHT
		if (randomMove == 0 && (this->matrix[this->minotaur.getY() + 1][this->minotaur.getX()].getType() == '.'
			|| this->matrix[this->minotaur.getY() + 1][this->minotaur.getX()].getType() == 'P')) {
			this->matrix[this->minotaur.getY()][this->minotaur.getX()] = '.';
			this->matrix[this->minotaur.getY() + 1][this->minotaur.getX()] = 'M';
			this->minotaur.setY(this->minotaur.getY() + 1);
			break;
		}
		else if (randomMove == 1 && (this->matrix[this->minotaur.getY() - 1][this->minotaur.getX()].getType() == '.'
			|| this->matrix[this->minotaur.getY() - 1][this->minotaur.getX()].getType() == 'P')) {
			this->matrix[this->minotaur.getY()][this->minotaur.getX()] = '.';
			this->matrix[this->minotaur.getY() - 1][this->minotaur.getX()] = 'M';
			this->minotaur.setY(this->minotaur.getY() - 1);
			break;
		}
		else if (randomMove == 2 && (this->matrix[this->minotaur.getY()][this->minotaur.getX() - 1].getType() == '.'
			|| this->matrix[this->minotaur.getY()][this->minotaur.getX() - 1].getType() == 'P')) {
			this->matrix[this->minotaur.getY()][this->minotaur.getX()] = '.';
			this->matrix[this->minotaur.getY()][this->minotaur.getX() - 1] = 'M';
			this->minotaur.setX(this->minotaur.getX() - 1);
			break;
		}
		else if (randomMove == 3 && (this->matrix[this->minotaur.getY()][this->minotaur.getX() + 1].getType() == '.'
			|| this->matrix[this->minotaur.getY()][this->minotaur.getX() + 1].getType() == 'P')) {
			this->matrix[this->minotaur.getY()][this->minotaur.getX()] = '.';
			this->matrix[this->minotaur.getY()][this->minotaur.getX() + 1] = 'M';
			this->minotaur.setX(this->minotaur.getX() + 1);
			break;
		}
	}
}
