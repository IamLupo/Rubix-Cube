#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <algorithm>

#include "Rubix_Cube.h"

using namespace std;

Rubix_Cube::Rubix_Cube() {
	grid = SOLVED_GRID;
}

Rubix_Cube::Rubix_Cube(const Rubix_Cube_Grid &g) {
	grid = g;
}

Rubix_Cube::~Rubix_Cube() {
}

void Rubix_Cube::Draw() {
	int i, j;
	
	// White
	for(i = 0; i < 3; i++) {
		cout << "      ";
		for(j = 0; j < 3; j++)
			cout << grid[i * 3 + j] << " ";
		cout << endl;
	}
	
	// Green, Red, Blue, Orange
	for(i = 0; i < 3; i++) {
		for(j = 0; j < 12; j++)
			cout << grid[i * 12 + j + 9] << " ";
		cout << endl;
	}
	
	// Yellow
	for(i = 0; i < 3; i++) {
		cout << "      ";
		for(j = 0; j < 3; j++)
			cout << grid[i * 3 + j + 45] << " ";
		cout << endl;
	}
}

void Rubix_Cube::Turn(const Rubix_Cube_Turn::Enum t) {
	int i, tr;
	Rubix_Cube_Color::Enum x, y, z;
	
	//Init
	tr = t / 3;
	
	switch(t % 3) {
		case 0:
			// Update Center
			x = grid[MOVEMENT_SETTINGS[tr][0][0]];
			y = grid[MOVEMENT_SETTINGS[tr][0][1]];
			grid[MOVEMENT_SETTINGS[tr][0][0]] = grid[MOVEMENT_SETTINGS[tr][0][2]];
			grid[MOVEMENT_SETTINGS[tr][0][1]] = grid[MOVEMENT_SETTINGS[tr][0][3]];
			grid[MOVEMENT_SETTINGS[tr][0][2]] = grid[MOVEMENT_SETTINGS[tr][0][4]];
			grid[MOVEMENT_SETTINGS[tr][0][3]] = grid[MOVEMENT_SETTINGS[tr][0][5]];
			grid[MOVEMENT_SETTINGS[tr][0][4]] = grid[MOVEMENT_SETTINGS[tr][0][6]];
			grid[MOVEMENT_SETTINGS[tr][0][5]] = grid[MOVEMENT_SETTINGS[tr][0][7]];
			grid[MOVEMENT_SETTINGS[tr][0][6]] = x;
			grid[MOVEMENT_SETTINGS[tr][0][7]] = y;
			
			// Update Sides
			x = grid[MOVEMENT_SETTINGS[tr][1][0]];
			y = grid[MOVEMENT_SETTINGS[tr][1][1]];
			z = grid[MOVEMENT_SETTINGS[tr][1][2]];
			grid[MOVEMENT_SETTINGS[tr][1][0]] = grid[MOVEMENT_SETTINGS[tr][1][3]];
			grid[MOVEMENT_SETTINGS[tr][1][1]] = grid[MOVEMENT_SETTINGS[tr][1][4]];
			grid[MOVEMENT_SETTINGS[tr][1][2]] = grid[MOVEMENT_SETTINGS[tr][1][5]];
			grid[MOVEMENT_SETTINGS[tr][1][3]] = grid[MOVEMENT_SETTINGS[tr][1][6]];
			grid[MOVEMENT_SETTINGS[tr][1][4]] = grid[MOVEMENT_SETTINGS[tr][1][7]];
			grid[MOVEMENT_SETTINGS[tr][1][5]] = grid[MOVEMENT_SETTINGS[tr][1][8]];
			grid[MOVEMENT_SETTINGS[tr][1][6]] = grid[MOVEMENT_SETTINGS[tr][1][9]];
			grid[MOVEMENT_SETTINGS[tr][1][7]] = grid[MOVEMENT_SETTINGS[tr][1][10]];
			grid[MOVEMENT_SETTINGS[tr][1][8]] = grid[MOVEMENT_SETTINGS[tr][1][11]];
			grid[MOVEMENT_SETTINGS[tr][1][9]] = x;
			grid[MOVEMENT_SETTINGS[tr][1][10]] = y;
			grid[MOVEMENT_SETTINGS[tr][1][11]] = z;
		break;
		case 1:
			// Update Center
			x = grid[MOVEMENT_SETTINGS[tr][0][4]];
			y = grid[MOVEMENT_SETTINGS[tr][0][5]];
			grid[MOVEMENT_SETTINGS[tr][0][4]] = grid[MOVEMENT_SETTINGS[tr][0][0]];
			grid[MOVEMENT_SETTINGS[tr][0][5]] = grid[MOVEMENT_SETTINGS[tr][0][1]];
			grid[MOVEMENT_SETTINGS[tr][0][0]] = x;
			grid[MOVEMENT_SETTINGS[tr][0][1]] = y;
			
			x = grid[MOVEMENT_SETTINGS[tr][0][6]];
			y = grid[MOVEMENT_SETTINGS[tr][0][7]];
			grid[MOVEMENT_SETTINGS[tr][0][6]] = grid[MOVEMENT_SETTINGS[tr][0][2]];
			grid[MOVEMENT_SETTINGS[tr][0][7]] = grid[MOVEMENT_SETTINGS[tr][0][3]];
			grid[MOVEMENT_SETTINGS[tr][0][2]] = x;
			grid[MOVEMENT_SETTINGS[tr][0][3]] = y;
			
			// Update Sides
			x = grid[MOVEMENT_SETTINGS[tr][1][0]];
			y = grid[MOVEMENT_SETTINGS[tr][1][1]];
			z = grid[MOVEMENT_SETTINGS[tr][1][2]];
			grid[MOVEMENT_SETTINGS[tr][1][0]] = grid[MOVEMENT_SETTINGS[tr][1][6]];
			grid[MOVEMENT_SETTINGS[tr][1][1]] = grid[MOVEMENT_SETTINGS[tr][1][7]];
			grid[MOVEMENT_SETTINGS[tr][1][2]] = grid[MOVEMENT_SETTINGS[tr][1][8]];
			grid[MOVEMENT_SETTINGS[tr][1][6]] = x;
			grid[MOVEMENT_SETTINGS[tr][1][7]] = y;
			grid[MOVEMENT_SETTINGS[tr][1][8]] = z;
			
			x = grid[MOVEMENT_SETTINGS[tr][1][3]],
			y = grid[MOVEMENT_SETTINGS[tr][1][4]],
			z = grid[MOVEMENT_SETTINGS[tr][1][5]],
			grid[MOVEMENT_SETTINGS[tr][1][3]] = grid[MOVEMENT_SETTINGS[tr][1][9]];
			grid[MOVEMENT_SETTINGS[tr][1][4]] = grid[MOVEMENT_SETTINGS[tr][1][10]];
			grid[MOVEMENT_SETTINGS[tr][1][5]] = grid[MOVEMENT_SETTINGS[tr][1][11]];
			grid[MOVEMENT_SETTINGS[tr][1][9]] = x;
			grid[MOVEMENT_SETTINGS[tr][1][10]] = y;
			grid[MOVEMENT_SETTINGS[tr][1][11]] = z;
		break;
		case 2:
			// Update Center
			x = grid[MOVEMENT_SETTINGS[tr][0][7]];
			y = grid[MOVEMENT_SETTINGS[tr][0][6]];
			grid[MOVEMENT_SETTINGS[tr][0][7]] = grid[MOVEMENT_SETTINGS[tr][0][5]];
			grid[MOVEMENT_SETTINGS[tr][0][6]] = grid[MOVEMENT_SETTINGS[tr][0][4]];
			grid[MOVEMENT_SETTINGS[tr][0][5]] = grid[MOVEMENT_SETTINGS[tr][0][3]];
			grid[MOVEMENT_SETTINGS[tr][0][4]] = grid[MOVEMENT_SETTINGS[tr][0][2]];
			grid[MOVEMENT_SETTINGS[tr][0][3]] = grid[MOVEMENT_SETTINGS[tr][0][1]];
			grid[MOVEMENT_SETTINGS[tr][0][2]] = grid[MOVEMENT_SETTINGS[tr][0][0]];
			grid[MOVEMENT_SETTINGS[tr][0][1]] = x;
			grid[MOVEMENT_SETTINGS[tr][0][0]] = y;
			
			// Update Sides
			x = grid[MOVEMENT_SETTINGS[tr][1][11]];
			y = grid[MOVEMENT_SETTINGS[tr][1][10]];
			z = grid[MOVEMENT_SETTINGS[tr][1][9]];
			grid[MOVEMENT_SETTINGS[tr][1][11]] = grid[MOVEMENT_SETTINGS[tr][1][8]];
			grid[MOVEMENT_SETTINGS[tr][1][10]] = grid[MOVEMENT_SETTINGS[tr][1][7]];
			grid[MOVEMENT_SETTINGS[tr][1][9]] = grid[MOVEMENT_SETTINGS[tr][1][6]];
			grid[MOVEMENT_SETTINGS[tr][1][8]] = grid[MOVEMENT_SETTINGS[tr][1][5]];
			grid[MOVEMENT_SETTINGS[tr][1][7]] = grid[MOVEMENT_SETTINGS[tr][1][4]];
			grid[MOVEMENT_SETTINGS[tr][1][6]] = grid[MOVEMENT_SETTINGS[tr][1][3]];
			grid[MOVEMENT_SETTINGS[tr][1][5]] = grid[MOVEMENT_SETTINGS[tr][1][2]];
			grid[MOVEMENT_SETTINGS[tr][1][4]] = grid[MOVEMENT_SETTINGS[tr][1][1]];
			grid[MOVEMENT_SETTINGS[tr][1][3]] = grid[MOVEMENT_SETTINGS[tr][1][0]];
			grid[MOVEMENT_SETTINGS[tr][1][2]] = x;
			grid[MOVEMENT_SETTINGS[tr][1][1]] = y;
			grid[MOVEMENT_SETTINGS[tr][1][0]] = z;
		break;
	}
}

Rubix_Cube_Moves Rubix_Cube::Shuffle(int l) {
	int i;
	Rubix_Cube_Turn::Enum v;
	Rubix_Cube_Moves r;
	
	for(i = 0; i < l; i++) {
		// Generate random move
		v = (Rubix_Cube_Turn::Enum)(rand() % 18);
		
		// Save move
		r.push_back(v);
		
		// Execute move
		Turn(v);
	}
	
	return r;
}

bool Rubix_Cube::isSame(const Rubix_Cube &x) {
	return (x.grid == grid);
}

bool Rubix_Cube::isSame(const Rubix_Cube_Grid &g) {
	int i;
	
	for(i = 0; i < g.size(); i++)
		if(g[i] != Rubix_Cube_Color::UNKNOWN && g[i] != grid[i])
			return false;
	
	return true;
}

bool Rubix_Cube::isSolved() {
	return (grid == SOLVED_GRID);
}

Rubix_Cube& Rubix_Cube::operator= (const Rubix_Cube& other) {
	grid = other.grid;
	
	return *this;
}

string draw(const Rubix_Cube_Moves &l) {
	int i;
	string s;
	
	//Init
	s = "";
	
	for(i = 0; i < l.size(); i++) {
		s += Rubix_Cube_Turn_2_str[l[i] + 1];
		
		if(i + 1 != l.size())
			s += ", ";
	}
	
	return s;
}

Rubix_Cube_Color::Enum Rubix_Cube::to_color(const string &s) {
	int d;
	vector<string>::iterator it;
	
	it = find(Rubix_Cube_Color_2_str.begin(), Rubix_Cube_Color_2_str.end(), s);
	if(it != Rubix_Cube_Color_2_str.end()) {
		d = distance(Rubix_Cube_Color_2_str.begin(), it) - 1;
		
		return (Rubix_Cube_Color::Enum)d;
	}
	
	return Rubix_Cube_Color::UNKNOWN;
}

Rubix_Cube_Turn::Enum Rubix_Cube::to_turn(const string &s) {
	int d;
	vector<string>::iterator it;
	
	it = find(Rubix_Cube_Turn_2_str.begin(), Rubix_Cube_Turn_2_str.end(), s);
	if(it != Rubix_Cube_Turn_2_str.end()) {
		d = distance(Rubix_Cube_Turn_2_str.begin(), it) - 1;
		
		return (Rubix_Cube_Turn::Enum)d;
	}
	
	return Rubix_Cube_Turn::UNKNOWN;
}