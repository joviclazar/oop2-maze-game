#include "pch.h"
#include "CaveMatrix.h"
#include "Cell.h"
#include <cstdlib>
#include "Item.h"

// ITEMS METHODS

bool CaveMatrix::hasHammer() const {
	for (const auto& item : items) {
		if (dynamic_cast<Hammer*>(item) != nullptr) {
			return true;
		}
	}
	return false;
}

bool CaveMatrix::hasShield() const {
	for (const auto& item : items) {
		if (dynamic_cast<Shield*>(item) != nullptr) {
			return true;
		}
	}
	return false;
}

bool CaveMatrix::hasFogOfWar() const {
	for (const auto& item : items) {
		if (dynamic_cast<FogOfWar*>(item) != nullptr) {
			return true;
		}
	}
	return false;
}

bool CaveMatrix::hasSword() const {
	for (const auto& item : items) {
		if (dynamic_cast<Sword*>(item) != nullptr) {
			return true;
		}
	}
	return false;
}

void CaveMatrix::itemsRegulation() {
	for (auto it = this->items.begin(); it != this->items.end();) {

		(*it)->decrementDuration();

		if ((*it)->getRemainingDuration() == 0) {
			std::cout << "You don't have " << (*it)->getType() << " anymore!" << std::endl;
			delete* it;
			it = items.erase(it);
		}
		else {
			++it;
		}
	}
}

void CaveMatrix::refillItem(const std::string& type) {
	for (auto it = this->items.begin(); it != this->items.end();) {
		if ((*it)->getType() == type) {
			(*it)->refillItem();
			return;
		}
		else {
			++it;
		}
	}
}

void CaveMatrix::removeItem(const std::string& type) {
	for (auto it = this->items.begin(); it != this->items.end();) {
		if ((*it)->getType() == type) {
			delete* it;
			it = items.erase(it);
		}
		else {
			++it;
		}
	}
}

void CaveMatrix::enableItem() {
	int itemNumber = rand() % 4;
	if (itemNumber == 0) {
		if (!this->hasShield()) {
			this->items.insert(new Shield());
			std::cout << "You have picked up a shield!" << std::endl;
		}
		else {
			this->refillItem("Shield");
		}
	}
	else if (itemNumber == 1) {
		if (!this->hasSword()) {
			this->items.insert(new Sword());
			std::cout << "You have picked up a sword!" << std::endl;
		}
		else {
			this->refillItem("Sword");
		}
	}
	else if (itemNumber == 2) {
		if (!this->hasHammer()) {
			this->items.insert(new Hammer());
			std::cout << "You have picked up a hammer!" << std::endl;
		}
		else {
			this->refillItem("Hammer");
		}
	}
	else if (itemNumber == 3) {
		if (!this->hasFogOfWar()) {
			this->items.insert(new FogOfWar());
			std::cout << "You have picked up a fog of war!" << std::endl;
		}
		else {
			this->refillItem("FogOfWar");
		}
	}
}