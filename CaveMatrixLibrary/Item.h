#pragma once

class Item {
protected:
	int remainingDuration;
public:
	Item(int duration) : remainingDuration(duration) {}

	bool operator<(const Item& other) const {
		return this->remainingDuration < other.remainingDuration;
	}

	virtual std::string getType() const = 0;

	int getRemainingDuration() {
		return this->remainingDuration;
	}

	void decrementDuration() {
		if (remainingDuration > 0) {
			--this->remainingDuration;
		}
	}

	void refillItem() {
		this->remainingDuration = 4;
	}
};


class Sword : public Item {
public:
	Sword() : Item(4) {}
	Sword(int duration) : Item(duration) {}

	std::string getType() const override {
		return "Sword";
	}
};

class Shield : public Item {
public:
	Shield() : Item(4) {}
	Shield(int duration) : Item(duration) {}

	std::string getType() const override {
		return "Shield";
	}
};

class FogOfWar : public Item {
public:
	FogOfWar() : Item(4) {}
	FogOfWar(int duration) : Item(duration) {}

	std::string getType() const override {
		return "FogOfWar";
	}
};

class Hammer : public Item {
public:
	Hammer() : Item(4) {}
	Hammer(int duration) : Item(duration) {}

	std::string getType() const override {
		return "Hammer";
	}
};