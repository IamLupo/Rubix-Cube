#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <algorithm>

#include "Rubix_Cube.h"

Rubix_Cube::Rubix_Cube()
{
	this->_grid = SOLVED_GRID;
}

Rubix_Cube::Rubix_Cube(const Rubix_Cube_Grid& grid)
{
	this->_grid = grid;
}

Rubix_Cube::~Rubix_Cube()
{

}

void Rubix_Cube::Draw()
{
	int i, j;
	
	// White
	for(i = 0; i < 3; i++)
	{
		std::cout << "      ";

		for(j = 0; j < 3; j++)
			std::cout << static_cast<int8_t>(this->_grid[i * 3 + j]) << " ";

		std::cout << std::endl;
	}
	
	// Green, Red, Blue, Orange
	for(i = 0; i < 3; i++)
	{
		for(j = 0; j < 12; j++)
			std::cout << static_cast<int8_t>(this->_grid[i * 12 + j + 9]) << " ";

		std::cout << std::endl;
	}
	
	// Yellow
	for(i = 0; i < 3; i++)
	{
		std::cout << "      ";

		for(j = 0; j < 3; j++)
			std::cout << static_cast<int8_t>(this->_grid[i * 3 + j + 45]) << " ";
		
		std::cout << std::endl;
	}
}

void Rubix_Cube::Turn(const Rubix_Cube_Turn turn)
{
	Rubix_Cube_Color x, y, z;
	int tr = static_cast<int8_t>(turn) / 3;
	
	switch(static_cast<int8_t>(turn) % 3)
	{
		case 0:
			// Update Center
			x = this->_grid[MOVEMENT_SETTINGS[tr][0][0]];
			y = this->_grid[MOVEMENT_SETTINGS[tr][0][1]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][0]] = this->_grid[MOVEMENT_SETTINGS[tr][0][2]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][1]] = this->_grid[MOVEMENT_SETTINGS[tr][0][3]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][2]] = this->_grid[MOVEMENT_SETTINGS[tr][0][4]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][3]] = this->_grid[MOVEMENT_SETTINGS[tr][0][5]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][4]] = this->_grid[MOVEMENT_SETTINGS[tr][0][6]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][5]] = this->_grid[MOVEMENT_SETTINGS[tr][0][7]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][6]] = x;
			this->_grid[MOVEMENT_SETTINGS[tr][0][7]] = y;
			
			// Update Sides
			x = this->_grid[MOVEMENT_SETTINGS[tr][1][0]];
			y = this->_grid[MOVEMENT_SETTINGS[tr][1][1]];
			z = this->_grid[MOVEMENT_SETTINGS[tr][1][2]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][0]] = this->_grid[MOVEMENT_SETTINGS[tr][1][3]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][1]] = this->_grid[MOVEMENT_SETTINGS[tr][1][4]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][2]] = this->_grid[MOVEMENT_SETTINGS[tr][1][5]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][3]] = this->_grid[MOVEMENT_SETTINGS[tr][1][6]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][4]] = this->_grid[MOVEMENT_SETTINGS[tr][1][7]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][5]] = this->_grid[MOVEMENT_SETTINGS[tr][1][8]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][6]] = this->_grid[MOVEMENT_SETTINGS[tr][1][9]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][7]] = this->_grid[MOVEMENT_SETTINGS[tr][1][10]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][8]] = this->_grid[MOVEMENT_SETTINGS[tr][1][11]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][9]] = x;
			this->_grid[MOVEMENT_SETTINGS[tr][1][10]] = y;
			this->_grid[MOVEMENT_SETTINGS[tr][1][11]] = z;
		break;
		case 1:
			// Update Center
			x = this->_grid[MOVEMENT_SETTINGS[tr][0][4]];
			y = this->_grid[MOVEMENT_SETTINGS[tr][0][5]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][4]] = this->_grid[MOVEMENT_SETTINGS[tr][0][0]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][5]] = this->_grid[MOVEMENT_SETTINGS[tr][0][1]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][0]] = x;
			this->_grid[MOVEMENT_SETTINGS[tr][0][1]] = y;
			
			x = this->_grid[MOVEMENT_SETTINGS[tr][0][6]];
			y = this->_grid[MOVEMENT_SETTINGS[tr][0][7]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][6]] = this->_grid[MOVEMENT_SETTINGS[tr][0][2]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][7]] = this->_grid[MOVEMENT_SETTINGS[tr][0][3]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][2]] = x;
			this->_grid[MOVEMENT_SETTINGS[tr][0][3]] = y;
			
			// Update Sides
			x = this->_grid[MOVEMENT_SETTINGS[tr][1][0]];
			y = this->_grid[MOVEMENT_SETTINGS[tr][1][1]];
			z = this->_grid[MOVEMENT_SETTINGS[tr][1][2]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][0]] = this->_grid[MOVEMENT_SETTINGS[tr][1][6]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][1]] = this->_grid[MOVEMENT_SETTINGS[tr][1][7]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][2]] = this->_grid[MOVEMENT_SETTINGS[tr][1][8]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][6]] = x;
			this->_grid[MOVEMENT_SETTINGS[tr][1][7]] = y;
			this->_grid[MOVEMENT_SETTINGS[tr][1][8]] = z;
			
			x = this->_grid[MOVEMENT_SETTINGS[tr][1][3]],
			y = this->_grid[MOVEMENT_SETTINGS[tr][1][4]],
			z = this->_grid[MOVEMENT_SETTINGS[tr][1][5]],
			this->_grid[MOVEMENT_SETTINGS[tr][1][3]] = this->_grid[MOVEMENT_SETTINGS[tr][1][9]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][4]] = this->_grid[MOVEMENT_SETTINGS[tr][1][10]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][5]] = this->_grid[MOVEMENT_SETTINGS[tr][1][11]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][9]] = x;
			this->_grid[MOVEMENT_SETTINGS[tr][1][10]] = y;
			this->_grid[MOVEMENT_SETTINGS[tr][1][11]] = z;
		break;
		case 2:
			// Update Center
			x = this->_grid[MOVEMENT_SETTINGS[tr][0][7]];
			y = this->_grid[MOVEMENT_SETTINGS[tr][0][6]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][7]] = this->_grid[MOVEMENT_SETTINGS[tr][0][5]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][6]] = this->_grid[MOVEMENT_SETTINGS[tr][0][4]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][5]] = this->_grid[MOVEMENT_SETTINGS[tr][0][3]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][4]] = this->_grid[MOVEMENT_SETTINGS[tr][0][2]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][3]] = this->_grid[MOVEMENT_SETTINGS[tr][0][1]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][2]] = this->_grid[MOVEMENT_SETTINGS[tr][0][0]];
			this->_grid[MOVEMENT_SETTINGS[tr][0][1]] = x;
			this->_grid[MOVEMENT_SETTINGS[tr][0][0]] = y;
			
			// Update Sides
			x = this->_grid[MOVEMENT_SETTINGS[tr][1][11]];
			y = this->_grid[MOVEMENT_SETTINGS[tr][1][10]];
			z = this->_grid[MOVEMENT_SETTINGS[tr][1][9]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][11]] = this->_grid[MOVEMENT_SETTINGS[tr][1][8]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][10]] = this->_grid[MOVEMENT_SETTINGS[tr][1][7]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][9]] = this->_grid[MOVEMENT_SETTINGS[tr][1][6]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][8]] = this->_grid[MOVEMENT_SETTINGS[tr][1][5]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][7]] = this->_grid[MOVEMENT_SETTINGS[tr][1][4]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][6]] = this->_grid[MOVEMENT_SETTINGS[tr][1][3]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][5]] = this->_grid[MOVEMENT_SETTINGS[tr][1][2]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][4]] = this->_grid[MOVEMENT_SETTINGS[tr][1][1]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][3]] = this->_grid[MOVEMENT_SETTINGS[tr][1][0]];
			this->_grid[MOVEMENT_SETTINGS[tr][1][2]] = x;
			this->_grid[MOVEMENT_SETTINGS[tr][1][1]] = y;
			this->_grid[MOVEMENT_SETTINGS[tr][1][0]] = z;
		break;
	}
}

void Rubix_Cube::Turns(const Rubix_Cube_Moves& moves)
{	
	for(const Rubix_Cube_Turn& move : moves)
		Turn(move);
}

Rubix_Cube_Moves Rubix_Cube::Shuffle(int l)
{
	Rubix_Cube_Turn turn;
	Rubix_Cube_Moves moves;
	
	for(int i = 0; i < l; i++)
	{
		// Generate random move
		turn = static_cast<Rubix_Cube_Turn>(rand() % 18);
		
		// Save move
		moves.push_back(turn);
		
		// Execute move
		Turn(turn);
	}
	
	return moves;
}

bool Rubix_Cube::isSame(const Rubix_Cube& cube)
{
	return (this->_grid == cube._grid);
}

bool Rubix_Cube::isSame(const Rubix_Cube_Grid& grid)
{	
	for(int i = 0; i < grid.size(); i++)
	{
		if(grid[i] != Rubix_Cube_Color::UNKNOWN && this->_grid[i] != grid[i])
		{
			return false;
		}
	}

	return true;
}

bool Rubix_Cube::isSolved()
{
	return (this->_grid == SOLVED_GRID);
}

Rubix_Cube& Rubix_Cube::operator= (const Rubix_Cube& other)
{
	this->_grid = other._grid;
	
	return *this;
}

std::string draw(const Rubix_Cube_Moves& moves)
{
	std::string s  = "";;

	for(int i = 0; i < moves.size(); i++)
	{
		auto move = moves[i];

		s += Rubix_Cube_Turn_2_str[static_cast<int8_t>(move) + 1];
		
		if(i + 1 != moves.size())
			s += ", ";
	}
	
	return s;
}

Rubix_Cube_Color Rubix_Cube::to_color(const std::string& str)
{
	auto it = std::find(Rubix_Cube_Color_2_str.begin(), Rubix_Cube_Color_2_str.end(), str);
	if(it != Rubix_Cube_Color_2_str.end())
	{
		auto d = std::distance(Rubix_Cube_Color_2_str.begin(), it) - 1;
		
		return static_cast<Rubix_Cube_Color>(d);
	}
	
	return Rubix_Cube_Color::UNKNOWN;
}

Rubix_Cube_Turn Rubix_Cube::to_turn(const std::string& str)
{
	auto it = std::find(Rubix_Cube_Turn_2_str.begin(), Rubix_Cube_Turn_2_str.end(), str);
	if(it != Rubix_Cube_Turn_2_str.end())
	{
		auto d = std::distance(Rubix_Cube_Turn_2_str.begin(), it) - 1;
		
		return static_cast<Rubix_Cube_Turn>(d);
	}
	
	return Rubix_Cube_Turn::UNKNOWN;
}
