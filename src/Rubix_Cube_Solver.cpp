#include <iostream>
#include <algorithm>
#include <thread>

#include "Rubix_Cube_Solver.h"

Rubix_Cube_Solver::Rubix_Cube_Solver()
{

}

Rubix_Cube_Solver::~Rubix_Cube_Solver()
{
	
}

int Rubix_Cube_Solver::total(Rubix_Cube& rc)
{
	int r = 0;
	
	for(int i = 0; i < rc_template.steps.size(); i++)
		if(rc.isSame(rc_template.steps[i]))
			r++;
	
	return r;
}

/*
	Brutefore
	
	This is start function for bruteforcing.
	This will start to bruteforce all depths 1 by 1 till result.
*/
void Rubix_Cube_Solver::bruteforce(const Rubix_Cube& rc)
{
	//Init
	rc_start = rc;
	rc_end = rc;
	
	for(int i = 1; i <= 7; i++)
	{
		// Debug
		//std::cout << "Step " << i << ":" << std::endl;

		//Load template
		rc_template.load("project", i);
		
		// Debug
		//std::cout << rc_template.moves.size() << std::endl;
		
		step_total = 0;

		// Check moves we already learned
		for(int j = 0; j < rc_template.steps.size(); j++)
		{
			for(const Rubix_Cube_Moves &moves : rc_template.moves) {
				Rubix_Cube rc2 = rc_end;

				rc2.Turns(moves);

				if(total(rc2) > step_total)
				{
					rc_end = rc2;
					step_total = total(rc2);
					
					// Debug
					//std::cout << "Already learned move: " << draw(moves) << std::endl;

					break;
				}
			}
		}

		if(step_total == rc_template.steps.size())
			continue;
		
		while(step_total != rc_template.steps.size())
		{
			//if(i >= 3 || (i == 2 && step_total >= 3))
			//if(i >= 5)
			//	return;

			moves = {};

			//Debug
			std::cout << "Step	Total	Depth" << std::endl;

			for(int j = 1; j < 15; j++)
			{
				//Debug
				std::cout << i << "	" << step_total << "	" << j << std::endl;
				
				// Bruteforce Depth
				if(_bruteforce(j))
					break;
			}
			
			//Save moves
			rc_template << moves;
		}
		
		//Debug
		//std::cout << "--------------------" << std::endl;
	}
}

bool Rubix_Cube_Solver::_bruteforce(int max)
{
	std::vector<std::thread> threads;
	std::vector<Search_Result> results(18);
	
	bruteforce_found = false;

	for(int i = 0; i < 18; i++)
	{
		threads.emplace_back([&, i]()
		{
			Search_Result local;
			local.step_total = step_total;
			
			Rubix_Cube start = rc_end;
			start.Turn((Rubix_Cube_Turn)i);
			
			bool found = false;

			if(max == 1)
			{
				int score = total(start);
				
				if(score > local.step_total)
				{
					local.step_total = score;
					local.rc_end = start;

					found = true;
				}
			}
			else
			{
				found = _bruteforce(start, i, 2, max, local);
			}

			if(found)
			{
				local.moves.insert(local.moves.begin(), static_cast<Rubix_Cube_Turn>(i));

				bruteforce_found = true;
				
				std::cout << "Thread " << i << " learned new moves: " << draw(local.moves) << std::endl;
			}

			results[i] = local;
		});
	}

	for(auto& t : threads)
		t.join();

	// merge results
	for(const auto& r : results)
	{
		if(r.step_total > step_total)
		{
			step_total = r.step_total;
			rc_end = r.rc_end;
			moves = r.moves;
			
			return true;
		}
	}

	return false;
}

bool Rubix_Cube_Solver::_bruteforce(const Rubix_Cube& rc, int t, int level, int max, Search_Result& result)
{
	Rubix_Cube rc2;

	for(int i = 0; i < 18; i++)
	{
		if(bruteforce_found)
			return false;
		
		// prevent reversing same face immediately
		if(t != -1 && (t / 3 == i / 3))
			continue;

		rc2 = rc;
		rc2.Turn(static_cast<Rubix_Cube_Turn>(i));
		
		// leaf
		if(level == max)
		{
			int score = total(rc2);

			if(score > result.step_total)
			{
				result.step_total = score;
				result.rc_end = rc2;

				result.moves.clear();
				result.moves.push_back(static_cast<Rubix_Cube_Turn>(i));
				return true;
			}
		}
		else
		{
			if(_bruteforce(rc2, i, level + 1, max, result))
			{
				// unwind step: build path backwards (your design)
				result.moves.insert(result.moves.begin(), static_cast<Rubix_Cube_Turn>(i));

				return true;
			}
		}
	}

	return false;
}
