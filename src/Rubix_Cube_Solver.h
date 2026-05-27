#ifndef RUBIX_CUBE_SOLVER_H
#define RUBIX_CUBE_SOLVER_H

#include <vector>
#include <mutex>

#include "Rubix_Cube.h"
#include "Rubix_Cube_Template.h"

struct Search_Result
{
    int step_total = -1;
    Rubix_Cube rc_end;
    Rubix_Cube_Moves moves;
};

class Rubix_Cube_Solver
{
	private:
		int total(Rubix_Cube& rc);
	
	public:
		Rubix_Cube        	rc_start;
		Rubix_Cube        	rc_end;
		Rubix_Cube_Moves	moves;
		Rubix_Cube_Template	rc_template;
		std::mutex			result_mutex;
		int					step_total;
		bool				bruteforce_found;

		Rubix_Cube_Solver();
		~Rubix_Cube_Solver();
		
		void bruteforce(const Rubix_Cube& rc);

		bool _bruteforce(int max);
		bool _bruteforce(const Rubix_Cube& rc, int t, int level, int max, Search_Result& result);
};

#endif // RUBIX_CUBE_SOLVER_H
