#include <iostream>

#include "Rubix_Cube.h"
#include "Rubix_Cube_Solver.h"

using namespace std;

void case_solve()
{
	Rubix_Cube rc;
	Rubix_Cube_Solver rcs;
	Rubix_Cube_Moves moves;
	
	// Shuffle
	moves = rc.Shuffle(100);
	
	// Solve
	rcs.bruteforce(rc);
	
	//Draw
	//rc.Draw();
	//cout << "Shuffle: " << draw(moves) << endl;
	//rcs.rc_end.Draw();
	//cout << "Solved: " << draw(rcs.moves) << endl;
}

void case_template()
{
	Rubix_Cube rc;
	Rubix_Cube_Template t;
	Rubix_Cube_Moves m;
	
	// Generate some moves
	m = rc.Shuffle(3);
	
	// Load Project step 1
	t.load("project", 1);
	
	t << m;
}

void case_input()
{
	cout << "Color:" << endl;
	cout << static_cast<int8_t>(Rubix_Cube::to_color("RED")) << endl;
	cout << static_cast<int8_t>(Rubix_Cube::to_color("REED")) << endl;
	cout << endl;
	
	cout << "Turn:" << endl;
	cout << static_cast<int8_t>(Rubix_Cube::to_turn("F")) << endl;
	cout << static_cast<int8_t>(Rubix_Cube::to_turn("F'")) << endl;
	cout << static_cast<int8_t>(Rubix_Cube::to_turn("TROLOLO")) << endl;
}

Rubix_Cube_Turn random_turn()
{
    return static_cast<Rubix_Cube_Turn>(std::rand() % 18);
}

int main()
{
	//Init
	std::srand(static_cast<unsigned>(time(nullptr)));
	
	for(int i = 0; i < 100000; i++) {
		case_solve();
	}
	
	//case_template();
	//case_input();
	
	return 0;
}
