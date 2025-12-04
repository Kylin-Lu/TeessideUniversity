/*
	GPF Week 6 - Maze Start Code
*/

#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>
#include <string>
#include <time.h>
#include <stdio.h>

#include "Framework.h"
#include "Cell.h"
using namespace std;

// Screen dimensions
int gScreenWidth{ 660 };
int gScreenHeight{ 600 };

// Delay to slow things down
int gTimeDelayMS{ 100 };

// Maze size as constants
constexpr int kMazeColumnsX{ 20 };
constexpr int kMazeRowsY{ 20 };

// Cell size
int CellWidth = 30;
int CellHeight = 30;

char map[kMazeRowsY][kMazeColumnsX];

// 2D array for maze map
Cell(*maze)[kMazeColumnsX] = new Cell[kMazeRowsY][kMazeColumnsX];

// Draw the maze
void DrawMaze() {
	for (int y = 0; y < kMazeRowsY; y++) {
		for (int x = 0; x < kMazeColumnsX; x++) {
			maze[y][x].DrawCell(x, y, map[y][x]);
		}
	}
}

// Output the maze in cmd
void OutputMaze() {
	for (int y = 0; y < kMazeRowsY; y++) {
		for (int x = 0; x < kMazeColumnsX; x++) {
			std::cout << map[y][x] << " ";
		}
		std::cout << std::endl;
	}
	std::cout << std::endl;
}

// Find the position of player
int X, Y, S;
void FindPlayer() {
	bool playerFound = false;
	for (int y = 0; y < kMazeRowsY; y++) {
		for (int x = 0; x < kMazeColumnsX; x++) {
			if (map[y][x] == 'P') {
				X = x;
				Y = y;
				playerFound = true;
				break;
			}
		}

		// Break when found
		if (playerFound) {
			playerFound = false;
			break;
		}
	}
}

// Delete the current goal
int GX, GY = 0;
void DeleteGoal() {
	bool goalFound = false;
	for (int y = 0; y < kMazeRowsY; y++) {
		for (int x = 0; x < kMazeColumnsX; x++) {
			if (map[y][x] == 'G') {
				map[y][x] = '.';
				goalFound = true;
				break;
			}
		}

		// Break when deleted
		if (goalFound) {
			goalFound = false;
			break;
		}
	}
}

// Check if the position is able to move to
bool goal = false;
bool Moveable(int x, int y) {
	if (map[y][x] == 'W') {
		return false;
	}
	else {
		if (map[y][x] == 'G') {
			goal = true;
		}
		return true;
	}
}

// Saving Maze
void SaveMaze(string fileName) {
	ofstream output(fileName);

	if (output.fail()) {
		std::cerr << "Could not open the file <" << fileName << "> for writing ." << std::endl;
		return;
	}

	for (int y = 0; y < kMazeRowsY; y++) {
		for (int x = 0; x < kMazeColumnsX; x++) {
			output << map[y][x] << " ";
		}
		output << std::endl;
	}

	output.close();
	std::cout << "Maze saved ." << std::endl;
}


// Loading Maze
void LoadMaze(string fileName) {
	ifstream input(fileName);

	if (input.fail()) {
		std::cerr << "Could not find the file <" << fileName << "> ." << std::endl;
		return;
	}

	char line[kMazeColumnsX * 2 + 1];
	for (int y = 0; y < kMazeRowsY; y++) {
		input.getline(line, kMazeColumnsX * 2 + 1, '\n');

		int x = 0;
		for (char c : line) {
			if (c != ' ') {
				map[y][x] = c;
				x++;
			}
		}
	}

	OutputMaze();

	input.close();
	std::cout << "Maze loaded ." << std::endl;
}

// Saving game
void SaveGame(int level) {
	ofstream output("SavedGame.txt");

	if (output.fail())
	{
		std::cerr << "Could not open the file <SavedGame.txt> for writing ." << std::endl;
		return;
	}

	/// The saved file is in the format of
	/// 'L' + ' ' + level id
	/// 'X' + ' ' + player X cordinate
	/// 'Y' + ' ' + player Y cordinate
	/// 'S' + ' ' + score
	/// 'X' + ' ' + goal X cordinate
	/// 'Y' + ' ' + goal Y cordinate

	output << "L " << level << std::endl;
	output << "X " << X << std::endl;
	output << "Y " << Y << std::endl;
	output << "S " << S << std::endl;
	output << "X " << GX << std::endl;
	output << "Y " << GY << std::endl;

	output.close();
	std::cout << "Game saved ." << std::endl;
}

// Loading game
int LoadGame() {
	ifstream input("SavedGame.txt");

	if (input.fail())
	{
		std::cerr << "Could not find the file <SavedGame.txt> ." << std::endl;
		return -1;
	}

	// Loading level
	char line[5];
	input.getline(line, 5, '\n');
	int level = (int)line[2] - 48;
	string fileName = "Maze" + to_string(level) + ".txt";
	LoadMaze(fileName);

	// Remove orginal player
	FindPlayer();
	map[Y][X] = '.';

	// Loading player information
	input.getline(line, 5, '\n');
	line[0] = ' ';
	X = stoi(line);

	input.getline(line, 5, '\n');
	line[0] = ' ';
	Y = stoi(line);

	input.getline(line, 5, '\n');
	line[0] = ' ';
	S = stoi(line);

	map[Y][X] = 'P';

	//Loading goal position
	input.getline(line, 5, '\n');
	line[0] = ' ';
	GX = stoi(line);

	input.getline(line, 5, '\n');
	line[0] = ' ';
	GY = stoi(line);

	if (GX != 0 && GY != 0) {
		DeleteGoal();
		map[GY][GX] = 'G';
	}

	OutputMaze();

	input.close();
	std::cout << "Game loaded ." << std::endl;

	return level;
}

int* RandomXY() {
	int* XY = new int[2];

	// Generate X and Y by srand of time
	srand(time(NULL));
	XY[0] = rand() % 18 + 1;
	XY[1] = rand() % 18 + 1;

	// Check if cell is empty
	while (map[XY[1]][XY[0]] != '.') {
		XY[0] = rand() % 18 + 1;
		XY[1] = rand() % 18 + 1;
	};

	return XY;
}

int main()
{
	int level = 1;
	S = 0;
	string fileName = "Maze" + to_string(level) + ".txt";
	LoadMaze(fileName);

	FindPlayer();
	DrawMaze();

	while (UpdateFramework())
	{
		// Movements
		switch (GetLastKeyPressed())
		{
		case EKeyPressed::eLeft:
			if (Moveable(X - 1, Y)) {
				map[Y][X] = '.';
				map[Y][X - 1] = 'P';
				X--;
			}
			break;

		case EKeyPressed::eRight:
			if (Moveable(X + 1, Y)) {
				map[Y][X] = '.';
				map[Y][X + 1] = 'P';
				X++;
			}
			break;

		case EKeyPressed::eUp:
			if (Moveable(X, Y - 1)) {
				map[Y][X] = '.';
				map[Y - 1][X] = 'P';
				Y--;
			}
			break;

		case EKeyPressed::eDown:
			if (Moveable(X, Y + 1)) {
				map[Y][X] = '.';
				map[Y + 1][X] = 'P';
				Y++;
			}
			break;

		case EKeyPressed::eSave:
			SaveGame(level);
			break;

		case EKeyPressed::eLoad:
			int temp = LoadGame();
			if (temp != -1) {
				level = temp;
			}
			break;
		}

		// When goal
		if (goal) {
			// For first three times
			if (S < 2) {
				goal = false;
				S++;
				level++;

				std::cout << "Level " + to_string(level - 1) << " finished , moving toward level " + to_string(level) << " ." << std::endl;
				fileName = "Maze" + to_string(level) + ".txt";
				LoadMaze(fileName);
				FindPlayer();
			}
			// After
			else {
				// Regenerate level
				goal = false;
				S++;
				level = rand() % 3 + 1;
				
				// Clean out the level
				fileName = "Maze" + to_string(level) + ".txt";
				LoadMaze(fileName);
				FindPlayer();
				map[Y][X] = '.';
				DeleteGoal();

				// Regenerate goal
				int* p = 0;
				p = RandomXY();
				GX = p[0];
				GY = p[1];
				map[p[1]][p[0]] = 'G';

				OutputMaze();

				// Regenerate player
				p = RandomXY();
				X = p[0];
				Y = p[1];
				map[p[1]][p[0]] = 'P';

				// Release pointer
				delete[]p;
				p = 0;

				std::cout << "Random level " + to_string(level) + " generated ." << std::endl;

				OutputMaze();
			}

			std::cout << "Score now : " + to_string(S) << std::endl;
		}

		DrawMaze();
	}

	return 0;
}
