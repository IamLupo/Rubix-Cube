#ifndef H_RUBIX_CUBE_SOLVER
#define H_RUBIX_CUBE_SOLVER

#include <vector>

#include "Rubix_Cube.h"
#include "Rubix_Cube_Template.h"

using namespace std;

class Rubix_Cube_Solver {
	private:
		int total(Rubix_Cube &rc);
	
	public:
		Rubix_Cube rc_start;
		Rubix_Cube rc_end;
		Rubix_Cube_Moves moves;
		Rubix_Cube_Template rc_template;
		int step_total;
		
		Rubix_Cube_Solver();
		~Rubix_Cube_Solver();
		
		void bruteforce(const Rubix_Cube &rc);
		bool _bruteforce(const Rubix_Cube &rc, int t, int level, int max);
};

#endif