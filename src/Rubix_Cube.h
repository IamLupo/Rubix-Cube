#ifndef RUBIX_CUBE_H
#define RUBIX_CUBE_H

#include <vector>
#include <string>
#include <cstdint>

enum class Rubix_Cube_Color : int8_t
{
	UNKNOWN = -1,
	WHITE = 0,
	GREEN = 1,
	RED = 2,
	BLUE = 3,
	ORANGE = 4,
	YELLOW = 5,
};

enum class Rubix_Cube_Turn : int8_t
{
	UNKNOWN = -1,
	L = 0,  L2 = 1,  L3 = 2,  //Left
	R = 3,  R2 = 4,  R3 = 5,  //Right
	U = 6,  U2 = 7,  U3 = 8,  //Up
	D = 9,  D2 = 10, D3 = 11, //Down
	F = 12, F2 = 13, F3 = 14, //Front
	B = 15, B2 = 16, B3 = 17, //Back
};

typedef std::vector<Rubix_Cube_Color> Rubix_Cube_Grid;

typedef std::vector<Rubix_Cube_Turn> Rubix_Cube_Moves;

static std::vector<std::string> Rubix_Cube_Color_2_str = {
	"UNKNOWN",
	"WHITE",
	"GREEN",
	"RED",
	"BLUE",
	"ORANGE",
	"YELLOW"
};

static std::vector<std::string> Rubix_Cube_Turn_2_str = {
	"UNKNOWN",
	"L", "L2", "L'",
	"R", "R2", "R'",
	"U", "U2", "U'",
	"D", "D2", "D'",
	"F", "F2", "F'",
	"B", "B2", "B'",
};

static Rubix_Cube_Grid SOLVED_GRID = {
	                  Rubix_Cube_Color::WHITE, Rubix_Cube_Color::WHITE, Rubix_Cube_Color::WHITE,
	                  Rubix_Cube_Color::WHITE, Rubix_Cube_Color::WHITE, Rubix_Cube_Color::WHITE,
	                  Rubix_Cube_Color::WHITE, Rubix_Cube_Color::WHITE, Rubix_Cube_Color::WHITE,
	Rubix_Cube_Color::GREEN, Rubix_Cube_Color::GREEN, Rubix_Cube_Color::GREEN, Rubix_Cube_Color::RED, Rubix_Cube_Color::RED, Rubix_Cube_Color::RED, Rubix_Cube_Color::BLUE, Rubix_Cube_Color::BLUE, Rubix_Cube_Color::BLUE, Rubix_Cube_Color::ORANGE, Rubix_Cube_Color::ORANGE, Rubix_Cube_Color::ORANGE,
	Rubix_Cube_Color::GREEN, Rubix_Cube_Color::GREEN, Rubix_Cube_Color::GREEN, Rubix_Cube_Color::RED, Rubix_Cube_Color::RED, Rubix_Cube_Color::RED, Rubix_Cube_Color::BLUE, Rubix_Cube_Color::BLUE, Rubix_Cube_Color::BLUE, Rubix_Cube_Color::ORANGE, Rubix_Cube_Color::ORANGE, Rubix_Cube_Color::ORANGE,
	Rubix_Cube_Color::GREEN, Rubix_Cube_Color::GREEN, Rubix_Cube_Color::GREEN, Rubix_Cube_Color::RED, Rubix_Cube_Color::RED, Rubix_Cube_Color::RED, Rubix_Cube_Color::BLUE, Rubix_Cube_Color::BLUE, Rubix_Cube_Color::BLUE, Rubix_Cube_Color::ORANGE, Rubix_Cube_Color::ORANGE, Rubix_Cube_Color::ORANGE,
	                Rubix_Cube_Color::YELLOW, Rubix_Cube_Color::YELLOW, Rubix_Cube_Color::YELLOW,
					Rubix_Cube_Color::YELLOW, Rubix_Cube_Color::YELLOW, Rubix_Cube_Color::YELLOW,
					Rubix_Cube_Color::YELLOW, Rubix_Cube_Color::YELLOW, Rubix_Cube_Color::YELLOW,
};

static std::vector<std::vector<std::vector<int>>> MOVEMENT_SETTINGS = {
	{// Left
		{// Center
			35, 34,
			33, 21,
			9, 10,
			11, 23,
		},
		{ //Sides
			45, 48, 51, 
			44, 32, 20,
			0, 3, 6,
			12, 24, 36,
		}
	},
	{// Right
		{// Center
			39, 40,
			29, 41,
			17, 16,
			15, 27,
		},
		{ //Sides
			47, 50, 53, 
			42, 30, 18,
			2, 5, 8,
			14, 26, 38,
		}
	},
	{// Up
		{// Center
			6, 7,
			8, 5,
			2, 1,
			0, 3,
		},
		{ //Sides
			15, 16, 17, 
			18, 19, 20,
			9, 10, 11,
			12, 13, 14,
		}
	},
	{// Down
		{// Center
			47, 50,
			53, 52,
			51, 48,
			45, 46,
		},
		{ //Sides
			39, 40, 41, 
			42, 43, 44,
			33, 34, 35,
			36, 37, 38,
		}
	},
	{// Front
		{// Center
			14, 26,
			38, 37,
			36, 24,
			12, 13,
		},
		{ //Sides
			15, 27, 39, 
			47, 46, 45,
			35, 23, 11,
			6, 7, 8,
		}
	},
	{// Back
		{// Center
			18, 30,
			42, 43,
			44, 32,
			20, 19,
		},
		{ //Sides
			17, 29, 41, 
			53, 52, 51,
			33, 21, 9,
			0, 1, 2,
		}
	},
};

class Rubix_Cube {
	private:
		Rubix_Cube_Grid _grid;
	
	public:
		Rubix_Cube();
		Rubix_Cube(const Rubix_Cube_Grid& grid);
		~Rubix_Cube();
		
		Rubix_Cube& operator= (const Rubix_Cube& other);
		
		void Draw();
		
		void Turn(const Rubix_Cube_Turn turn);
		void Turns(const Rubix_Cube_Moves& moves);
		
		Rubix_Cube_Moves Shuffle(int l);
		
		bool isSame(const Rubix_Cube& cube);
		bool isSame(const Rubix_Cube_Grid& grid);
		
		bool isSolved();
		
		static Rubix_Cube_Color to_color(const std::string& str);
		static Rubix_Cube_Turn to_turn(const std::string& str);
};

std::string draw(const Rubix_Cube_Moves& moves);

#endif // RUBIX_CUBE_H
