#include <iostream>
#include <vector>
#include <cassert>
#include <cstdlib>
#include <array>
#include <utility>
#include <chrono>
#include <thread>
#include <string>
#include <fstream>

using Sizet = std::size_t;

const char* CMD_ARGS_FORMAT_MESSAGE = "\t\tFormat argumentow:\n"
			"\tszerokosc wysokosc tickrate [ustawienie_start]\n"
			"- szerokosc, wysokosc to wymiary planszy\n"
			"- tickrate to odwrotnosc czestotliwosci odswiezania planszy w milisekundach\n"
			"- ustawienie_start to sciezka do pliku z ustawieniem poczatkowym\n";

class GameMatrix {
	Sizet width_;
	Sizet height_;
	std::vector<bool> matrixData_;
	constexpr static char liveChar = '#';
	constexpr static char deadChar = ' ';
public:
	using ElementRefType = decltype(matrixData_)::reference;
	using ElementType = decltype(matrixData_)::value_type;
	GameMatrix(Sizet width, Sizet height) 
		: width_(width),
		  height_(height),
		  matrixData_(width * height) { }
	ElementRefType operator()(int x, int y) {
		return matrixData_[matrixDataIndexFromCell(x, y)];
	}
	// zwraca wartoœæ zamiast referencji dziêki czemu mo¿e byc const qualified
	ElementType at(int x, int y) const {
		return matrixData_[matrixDataIndexFromCell(x, y)];
	}
	void updateDisplay() const {
		std::system("cls");
		print();
	}
	Sizet getWidth() const {
		return width_;
	}
	Sizet getHeight() const {
		return height_;
	}
	int neighborsAliveCount(int x, int y) const {
		std::array<std::pair<int, int>, 8> neighborCellCoords = {
			std::pair<int, int>{x - 1, y - 1},
			std::pair<int, int>{x    , y - 1},
			std::pair<int, int>{x + 1, y - 1},
			std::pair<int, int>{x + 1, y    },
			std::pair<int, int>{x + 1, y + 1},
			std::pair<int, int>{x    , y + 1},
			std::pair<int, int>{x - 1, y + 1},
			std::pair<int, int>{x - 1, y    },
		};
		int aliveNeighborsCount = 0;
		for(const auto& i : neighborCellCoords) {
			// jeœli ten s¹siad istnieje i ¿yje
			if(atIfExists(i.first, i.second)) {
				aliveNeighborsCount++;
			}
		}
		return aliveNeighborsCount;
	}
	bool cellExists(int x, int y) const {
		return x >= 0 && x < width_ && y >= 0 && y < height_;
	}
	friend bool operator==(const GameMatrix& lhs, const GameMatrix& rhs);
private:
	Sizet matrixDataIndexFromCell(int x, int y) const {
		assert(cellExists(x,y));
		return y * width_ + x;
	}
	void print() const {
		for(Sizet i = 0; i < height_; i++) {
			for(Sizet j = 0; j < width_; j++) {
				std::cout << (this->at(j, i) ? liveChar : deadChar);
			}
			std::cout << "\n";
		}
		std::cout << std::flush;
	}
	// zwraca at je¿eli koórka istnieje, w przeciwnym wypadku false
	bool atIfExists(int x, int y) const {
		if(cellExists(x,y)) {
			return this->at(x, y);
		} else {
			return false;
		}
	}
};
bool operator==(const GameMatrix& lhs, const GameMatrix& rhs) {
	return lhs.getWidth() == rhs.getWidth()
		&& lhs.getHeight() == rhs.getHeight()
		&& lhs.matrixData_ == rhs.matrixData_;
}

struct CmdArgs {
	Sizet width;
	Sizet height;
	int tickrate;
	char* initialPosFilePath;
};

bool parseCmdArgs(int argc, char* argv[], CmdArgs* args) {
	using std::cerr;
	if(argc != 4 && argc != 5) {
		cerr << "Zla liczba argumentow.\n";
		return false;
	}
	long long width = 0, height = 0;
	int tickrate = 0;
	try {
		width = std::stoll(argv[1]);
		height = std::stoll(argv[2]);
		tickrate = std::stoll(argv[3]);
	}
	catch(const std::exception& e) {
		cerr << e.what();
		return false;
	}
	if(width <= 0 || height <= 0 || tickrate <= 0) {
		cerr << "Wartosci musza byc dodatnie.\n";
		return false;
	}
	if(argc == 5) {
		args->initialPosFilePath = argv[4];
	}
	args->width = width;
	args->height = height;
	args->tickrate = tickrate;
	return true;
}

// zwraca vector par (x,y) przez parametr
 bool getInitialCoordsFromFile(const char* path, std::vector<std::pair<int, int>>* coords) {
	std::ifstream file(path);
	if(!file.good()) {
		std::cerr << "Nie udalo sie otworzyc pliku z ustawieniem poczatkowym.";
		return false;
	}
	std::pair<int, int> point;
	while(file >> point.first >> point.second) {
		coords->push_back(point);
	}
	return true;
}

void sleep(int ms) {
	std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

int main(int argc, char* argv[]) {
	// w³¹cza pe³ne buforowanie dla stdout co znacznie poprawia wydajnoœæ
	std::setvbuf(stdout, nullptr, _IOFBF, BUFSIZ);

	CmdArgs cmdArgs = { };
	if(!parseCmdArgs(argc, argv, &cmdArgs)) {
		std::cerr << CMD_ARGS_FORMAT_MESSAGE;
		return 1;
	}
	std::vector<std::pair<int, int>> initialCoords;
	if(cmdArgs.initialPosFilePath && !getInitialCoordsFromFile(cmdArgs.initialPosFilePath, &initialCoords)) {
		return 1;
	}

	const Sizet width = cmdArgs.width;
	const Sizet height = cmdArgs.height;
	const int tickrate = cmdArgs.tickrate;
	GameMatrix newMatrix(width, height);
	GameMatrix oldMatrix(width, height);
	
	// wype³nij planszê danymi pocz¹tkowymi z plkiu
	for(const auto& i : initialCoords) {
		if(newMatrix.cellExists(i.first, i.second)) {
			newMatrix(i.first, i.second) = true;
		}
	}


	/*newMatrix(11, 1) = true;
	newMatrix(11, 2) = true;
	newMatrix(12, 1) = true;
	newMatrix(12, 2) = true;

	newMatrix(30, 15) = true;
	newMatrix(31, 15) = true;
	newMatrix(32, 15) = true;
	newMatrix(30, 16) = true;
	newMatrix(31, 17) = true;*/

	newMatrix.updateDisplay();
	
	while(true) {
		oldMatrix = newMatrix;
		for(Sizet y = 0; y < height; y++) {
			for(Sizet x = 0; x < width; x++) {
				bool isAlive = oldMatrix(x, y);
				int aliveNeighborsCount = oldMatrix.neighborsAliveCount(x, y);
				if(isAlive && (aliveNeighborsCount < 2 || aliveNeighborsCount > 3)) {
					newMatrix(x, y) = false;
				} else if(!isAlive && aliveNeighborsCount == 3) {
					newMatrix(x, y) = true;
				}
			}
		}
		newMatrix.updateDisplay();
		if(newMatrix == oldMatrix) {
			break;
		}
		sleep(tickrate);
	}

	std::cout << "\n\tkoniec" << std::endl;

	return 0;
}
