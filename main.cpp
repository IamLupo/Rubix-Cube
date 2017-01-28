#include <iostream>

#include "Rubix_Cube.h"
#include "Rubix_Cube_Solver.h"

using namespace std;

void case_solve() {
	Rubix_Cube rc;
	Rubix_Cube_Solver rcs;
	Rubix_Cube_Moves moves;
	
	// Shuffle
	moves = rc.Shuffle(100);
	
	// Solve
	rcs.bruteforce(rc);
	
	//Draw
	rc.Draw();
	cout << "Shuffle: " << draw(moves) << endl;
	rcs.rc_end.Draw();
	cout << "Solved: " << draw(rcs.moves) << endl;
}

void case_template() {
	Rubix_Cube rc;
	Rubix_Cube_Template t;
	Rubix_Cube_Moves m;
	
	// Generate some moves
	m = rc.Shuffle(3);
	
	// Load Project step 1
	t.load("project", 1);
	
	t << m;
}

void case_input() {
	cout << "Color:" << endl;
	cout << Rubix_Cube::to_color("RED") << endl;
	cout << Rubix_Cube::to_color("REED") << endl;
	cout << endl;
	
	cout << "Turn:" << endl;
	cout << Rubix_Cube::to_turn("F") << endl;
	cout << Rubix_Cube::to_turn("F'") << endl;
	cout << Rubix_Cube::to_turn("TROLOLO") << endl;
}

int main() {
	//Init
	srand(time(NULL)); /* random seed: */
	
	for(int i = 1; i < 1000; i++) {
		case_solve();
	}
	
	//case_template();
	//case_input();
	
	return 0;
}
