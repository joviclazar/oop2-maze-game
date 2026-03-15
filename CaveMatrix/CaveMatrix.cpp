// Projekat OOP2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "CaveMatrix.h"
#include "Cell.h"
#include <chrono>
#include <string>

void inputHelperFunction(int& height, int& width, int& numberOfItems);
bool argumentsCheck(const int& argc, char* args[]);

int main(int argc, char* args[])
{
	/*if (!argumentsCheck(argc, args)) {
		return 1;
	}*/

	int height = 0;
	int width = 0;
	int numberOfItems = 0;
	inputHelperFunction(height, width, numberOfItems);
	CaveMatrix cave(height, width);
	std::string move;
	auto startTime = std::chrono::high_resolution_clock::now();
	cave.generate(numberOfItems);
	auto endTime = std::chrono::high_resolution_clock::now();
	auto durationOfGenerating = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
	std::cout << "Elapsed time for generating maze: " << durationOfGenerating.count() << " milliseconds" << std::endl;
	while (true) {
		if (cave.getEndCondition()) {
			std::cout << "Game has ended!" << std::endl;
			saveReport(cave.getPlayer(), cave.getMinotaur(), cave, durationOfGenerating.count());
			break;
		}
		std::cout << cave;
		std::cout << "Enter your move: ";
		std::getline(std::cin, move);
		if (std::cin.fail()) {
			std::cout << "That's not a valid input for move! Try again." << std::endl;
			std::cin.clear();
			std::cin.ignore(1000, '\n');
			continue;
		}
		if (move.length() > 1) {
			std::cout << "You need to input only one lowercase character!" << std::endl;
			continue;
		}
		if (move[0] == 'q') {
			std::cout << "Game has ended!" << std::endl;
			saveReport(cave.getPlayer(), cave.getMinotaur(), cave, durationOfGenerating.count());
			break;
		}
		cave.makeMove(move[0]);
		cave.itemsRegulation();
	}
}

bool argumentsCheck(const int& argc, char* args[]) {
	if (argc != 4) {
		std::cout << "Nije unet adekvatan broj argumenata." << std::endl;
		std::cout << "Potrebno je pokrenuti program u sledecemormatu:" << std::endl;
		std::cout << "<naziv_fajla.exe> <visina lavirinta> < irina lavirinta> <broj predmeta>" << std::endl;
		return false;
	}
	if (std::atoi(args[1]) < 15 || std::atoi(args[2]) < 15) {
		std::cout << "Visina i  irina lavirinta moraju biti >= 15!" << std::endl;
		return false;
	}
	if (std::atoi(args[3]) < 5) {
		std::cout << "Broj predmeta mora biti >= 5!" << std::endl;
		return false;
	}
	return true;
}

void inputHelperFunction(int& height, int& width, int& numberOfItems) {
	while (true) {
		std::cout << "Please enter a height greater or equal than 15: ";
		std::cin >> height;

		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(1000, '\n');
			std::cout << "Invalid input! Please enter a valid number." << std::endl;
		}
		else if (height < 15) {
			std::cout << "The number must be greater than 15. Try again." << std::endl;
		}
		else {
			break;
		}
	}
	while (true) {
		std::cout << "Please enter a width greater or equal than 15: ";
		std::cin >> width;

		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(1000, '\n');
			std::cout << "Invalid input! Please enter a valid number." << std::endl;
		}
		else if (height < 15) {
			std::cout << "The number must be greater than 15. Try again." << std::endl;
		}
		else {
			break;
		}
	}
	while (true) {
		std::cout << "Please enter a number of items greater or equal than 3: ";
		std::cin >> numberOfItems;

		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(1000, '\n');
			std::cout << "Invalid input! Please enter a valid number." << std::endl;
		}
		else if (numberOfItems < 3) {
			std::cout << "The number must be greater or equal than 3. Try again." << std::endl;
		}
		else {
			break;
		}
	}
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
