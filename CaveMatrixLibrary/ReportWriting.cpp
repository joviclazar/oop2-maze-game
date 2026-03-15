#include "pch.h"
#include <iostream>
#include <fstream>
#include "CaveMatrix.h"
#include "Cell.h"
#include <string>

// SAVING REPORTS AFTER EACH GAME THAT IS FULLY FINISHED

// FUNCTION FOR GETING SEQUEL NUMBER FOR REPORT FILE,
// GETTING IT FROM ReportNumber.txt FILE AND INCREMENTING IT AFTER LOAD
// CREATING THAT FILE IF IT DOESN'T EXIST
int getReportNumber() {
	int reportNumber;
	std::ifstream inputStream;
	inputStream.open("ReportNumber.txt");
	if (inputStream.is_open()) {
		inputStream >> reportNumber;
		inputStream.close();
	}
	else {
		reportNumber = 1;
	}
	std::ofstream outputStream;
	outputStream.open("ReportNumber.txt");
	int intNum = reportNumber + 1;
	outputStream << intNum;
	outputStream.close();
	return reportNumber;
}

// SAVING REPORT: TIME NEEDED FOR MAZE GENERATION, MAZE ITSELF AND THE FINAL RESULT
void saveReport(Cell& player, Cell& minotaur, CaveMatrix& cave, int generationTime) {
	std::ofstream outputStream;
	int reportNumber = getReportNumber();
	std::string fileName = "Report";
	fileName.append(std::to_string(reportNumber));
	fileName.append(".txt");
	outputStream.open(fileName);
	if (!outputStream) {
		std::cerr << "Error while creating the report file!" << std::endl;
		return;
	}

	outputStream << "Outcome of the last game: " << std::endl;

	// IF PLAYER WON, HIS COORDINATES ARE SET TO 0, 0
	if (player.getX() == 0 && player.getY() == 0) {
		outputStream << "Player has won by escaping the maze!" << std::endl;
		// IF MINOTAUR IS KILLED, HIS COORDINATES ARE SET TO -1, -1
		if (minotaur.getX() == -1 && minotaur.getY() == -1) {
			outputStream << "And he had killed the Minotaur!" << std::endl;
		}
	}
	// IF PLAYER IS KILLED, HIS COORDINATES ARE SET TO -1, -1
	else if (player.getX() == -1 && player.getY() == -1) {
		outputStream << "Minotaur has killed the player!" << std::endl;
	}
	else {
		// RESULT IF PLAYER ENDED GAME BY ENTERING 'q'
		outputStream << "Game was ended by player quiting." << std::endl;
	}
	outputStream << cave;
	outputStream << "Time needed for generating cave: ";
	outputStream << generationTime << " microseconds" << std::endl;
	outputStream.close();
}