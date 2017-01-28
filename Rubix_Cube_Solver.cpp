#include <iostream>
#include <algorithm>

#include "Rubix_Cube_Solver.h"

using namespace std;

Rubix_Cube_Solver::Rubix_Cube_Solver() {

}

Rubix_Cube_Solver::~Rubix_Cube_Solver() {
	
}

int Rubix_Cube_Solver::total(Rubix_Cube &rc) {
	int i, r;
	
	//Init
	r = 0;
	
	for(i = 0; i < rc_template.steps.size(); i++)
		if(rc.isSame(rc_template.steps[i]))
			r++;
			
	return r;
}

/*
	Brutefore
	
	This is start function for bruteforcing.
	This will start to bruteforce all depths 1 by 1 till result.
*/
void Rubix_Cube_Solver::bruteforce(const Rubix_Cube &rc) {
	int i, j;
	
	//Init
	rc_start = rc;
	rc_end = rc;
	
	for(i = 1; i <= 1; i++) {
		//Load template
		rc_template.load("project", i);
		
		step_total = 0;
		
		//Debug
		cout << "Step " << i << ":" << endl;
		cout << "Step	Total	Depth" << endl;
		
		while(step_total != rc_template.steps.size()) {
			moves = {};
			
			for(j = 1; j < 15; j++) {
				//Debug
				cout << i << "	" << step_total << "	" << j << endl;
				
				// Bruteforce Depth
				if(_bruteforce(rc_end, -1, 0, j))
					break;
			}
			
			//Save moves
			rc_template << moves;
		}
		
		//Debug
		cout << "--------------------" << endl;
	}
}

/*
	Bruteforce recursive
	
	
*/
bool Rubix_Cube_Solver::_bruteforce(const Rubix_Cube &rc, int t, int level, int max) {
	int i;
	Rubix_Cube rc2;
	
	for(i = 0; i < 18; i++) {
		rc2 = rc;
		
		// Dont do two the same Turn
		if(t == -1 || t/3 != i/3) {
			// Turn
			rc2.Turn((Rubix_Cube_Turn::Enum)i);
			
			if(level + 1 == max) {
				if(total(rc2) > step_total) {
					// Save end state
					rc_end = rc2;
					
					// Save move
					moves.insert(moves.begin(), (Rubix_Cube_Turn::Enum)i);
					
					// Save total
					step_total = total(rc2);
					
					return true;
				}
			}
			else if(_bruteforce(rc2, i, level + 1, max)) {
				// Save move
				moves.insert(moves.begin(), (Rubix_Cube_Turn::Enum)i);
				
				return true;
			}
		}
	}
	
	return false;
}