#include "Ant.h"
#include "Beetle.h"
#include "MoveInfo.h"

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <tuple>

std::vector<std::tuple<int, int, char>> antMoves;
std::vector<std::tuple<int, int, char>> beetleMoves;

std::vector<std::tuple<int, int, char>> antBreeds;
std::vector<std::tuple<int, int, char>> beetleBreeds;

char antChar;
char beetleChar;

struct LocalAntInfo {
	char nearestBeetleDir = 'X';
};

char NearestAnt(char world[10][10], int r, int c) {
	char bestDir = 'X';
	int bestDist = 101;

	for (int rr = r - 1; rr >= 0; --rr) {
		if (world[rr][c] == antChar) {
			int d = r - rr;
			if (d < bestDist) { bestDist = d; bestDir = 'N'; }
			break;
		}
	}

	for (int rr = r + 1; rr < 10; ++rr) {
		if (world[rr][c] == antChar) {
			int d = rr - r;
			if (d < bestDist) { bestDist = d; bestDir = 'S'; }
			break;
		}
	}

	for (int cc = c + 1; cc < 10; ++cc) {
		if (world[r][cc] == antChar) {
			int d = cc - c;
			if (d < bestDist) { bestDist = d; bestDir = 'E'; }
			break;
		}
	}

	for (int cc = c - 1; cc >= 0; --cc) {
		if (world[r][cc] == antChar) {
			int d = c - cc;
			if (d < bestDist) { bestDist = d; bestDir = 'W'; }
			break;
		}
	}
	return bestDir;
}

char NearestBeetle(char world[10][10], int r, int c) {
	char bestDir = 'X';
	int bestDist = 101;

	for (int rr = r - 1; rr >= 0; --rr) {
		if (world[rr][c] == beetleChar) {
			int d = r - rr;
			if (d < bestDist) { bestDist = d; bestDir = 'N'; }
			break;
		}
	}

	for (int rr = r + 1; rr < 10; ++rr) {
		if (world[rr][c] == beetleChar) {
			int d = rr - r;
			if (d < bestDist) { bestDist = d; bestDir = 'S'; }
			break;
		}
	}

	for (int cc = c + 1; cc < 10; ++cc) {
		if (world[r][cc] == beetleChar) {
			int d = cc - c;
			if (d < bestDist) { bestDist = d; bestDir = 'E'; }
			break;
		}
	}

	for (int cc = c - 1; cc >= 0; --cc) {
		if (world[r][cc] == beetleChar) {
			int d = c - cc;
			if (d < bestDist) { bestDist = d; bestDir = 'W'; }
			break;
		}
	}
	return bestDir;
}


int main() {

	Ant ant;
	Beetle beetle;

	std::ifstream inputFile;

	//std::cout << "Enter world file name: ";
	std::string fileName;
	std::cin >> fileName;

	std::cin >> antChar;
	std::cin >> beetleChar;

	//std::cout << "Enter number of turns: ";
	int numTurns;
	std::cin >> numTurns;

	char world[10][10];

	for (int r = 0; r < 10; ++r) {
		for (int c = 0; c < 10; ++c) {
			world[r][c] = ' ';
		}
	}

	inputFile.open(fileName);

	if (!inputFile.is_open()) {
		std::cout << "Error opening file";
		return 1;
	}

	std::string line;

	//Initialize Grid with file info
	int r = 0;
	while (std::getline(inputFile, line)) {
		int c = 0;
		for (char antChar : line) {
			world[r][c] = antChar;
			c++;
		}
		r++;
	}

	//Print Initial Grid (COMMENT THIS BLOCK IN FINAL SUBMISSION!!!!! REMEMBER TO DO THIS IT'S REALLY IMPORTANT)
	std::cout << "TURN 0" << std::endl;
	for (int r = 0; r < 10; ++r) {
		for (int c = 0; c < 10; ++c) {
			//std::cout << "[";
			std::cout << world[r][c];
			//std::cout << "]";
		}
		std::cout << std::endl << std::endl;
	}

	//-------------------------------------------------------------------
	//
	//							MAIN GAME LOOP
	//
	//-------------------------------------------------------------------

	for (int turn = 0; turn < numTurns; turn++) {
		beetleMoves.clear();
		//Beetle Move Decisions
		//std::cout << "Beetle decisions: ";
		for (int c = 0; c < 10; ++c) {
			for (int r = 0; r < 10; ++r) {
				if (world[r][c] == beetleChar) {
					MoveInfo info;
					info.nearestTargetDir = NearestAnt(world, r, c);

					char decision = beetle.move(info);
					beetleMoves.emplace_back(r, c, decision);
				}

			}
		}

		//Beetle Moves
		for (std::tuple<int, int, char> move : beetleMoves) {
			bool emptyN, emptyS, emptyE, emptyW;

			int r = std::get<0>(move);
			int c = std::get<1>(move);

			emptyN = (r > 0 && world[r - 1][c] != beetleChar);
			emptyS = (r < 9 && world[r + 1][c] != beetleChar);
			emptyE = (c < 9 && world[r][c + 1] != beetleChar);
			emptyW = (c > 0 && world[r][c - 1] != beetleChar);

			switch (std::get<2>(move)) {
			case('N'):
				if (emptyN) {
					world[r][c] = ' ';
					world[r - 1][c] = beetleChar;
				}
				break;
			case('S'):
				if (emptyS) {
					world[r][c] = ' ';
					world[r + 1][c] = beetleChar;
				}
				break;
			case('E'):
				if (emptyE) {
					world[r][c] = ' ';
					world[r][c + 1] = beetleChar;
				}
				break;
			case('W'):
				if (emptyW) {
					world[r][c] = ' ';
					world[r][c - 1] = beetleChar;
				}
				break;
			default: continue;
			};

		}

		//Beetles Starve

		antMoves.clear();
		//Ant Move Decisions
		for (int c = 0; c < 10; ++c) {
			for (int r = 0; r < 10; ++r) {
				if (world[r][c] == antChar) {
					MoveInfo info;
					info.nearestTargetDir = NearestBeetle(world, r, c);

					char decision = ant.move(info);
					antMoves.emplace_back(r, c, decision);
				}
			}
		}

		//Ant Moves
		for (std::tuple<int, int, char> move : antMoves) {
			bool emptyN, emptyS, emptyE, emptyW;

			int r = std::get<0>(move);
			int c = std::get<1>(move);

			emptyN = (r > 0 && world[r - 1][c] == ' ');
			emptyS = (r < 9 && world[r + 1][c] == ' ');
			emptyE = (c < 9 && world[r][c + 1] == ' ');
			emptyW = (c > 0 && world[r][c - 1] == ' ');

			//Apply move
			switch (std::get<2>(move)) {
			case('N'):
				if (emptyN) {
					world[r][c] = ' ';
					world[r - 1][c] = antChar;
				}
				break;
			case('S'):
				if (emptyS) {
					world[r][c] = ' ';
					world[r + 1][c] = antChar;
				}
				break;
			case('E'):
				if (emptyE) {
					world[r][c] = ' ';
					world[r][c + 1] = antChar;
				}
				break;
			case('W'):
				if (emptyW) {
					world[r][c] = ' ';
					world[r][c - 1] = antChar;
				}
				break;
			default: continue;
			};

		}

		//Ant Breeding Decisions
		if ((turn + 1) % 3 == 0) {
			antBreeds.clear();

			for (int c = 0; c < 10; ++c) {
				for (int r = 0; r < 10; ++r) {
					if (world[r][c] == antChar) {
						MoveInfo info;
						info.emptyN = (r > 0 && world[r - 1][c] == ' ');
						info.emptyS = (r < 9 && world[r + 1][c] == ' ');
						info.emptyE = (c < 9 && world[r][c + 1] == ' ');
						info.emptyW = (c > 0 && world[r][c - 1] == ' ');

						char breedDir = ant.breed(info);

						antBreeds.emplace_back(r, c, breedDir);


					};
				}
			}
		

		//Ants breed
			for (std::tuple<int, int, char> breed : antBreeds) {

				int r = std::get<0>(breed);
				int c = std::get<1>(breed);

				switch (std::get<2>(breed)) {
				case('N'):
					world[r - 1][c] = antChar;
					break;
				case('S'):
					world[r + 1][c] = antChar;
					break;
				case('E'):
					world[r][c + 1] = antChar;
					break;
				case('W'):
					world[r][c - 1] = antChar;
					break;
				default: continue;
				};
			}
		}

		//Beetle Breeding Decisions

		//Print Grid After First Turn
		std::cout << "TURN " << (turn + 1) << std::endl;
		for (int r = 0; r < 10; ++r) {
			for (int c = 0; c < 10; ++c) {
				//std::cout << "[";
				std::cout << world[r][c];
				//std::cout << "]";
			}
			std::cout << std::endl;
		}
	}
}