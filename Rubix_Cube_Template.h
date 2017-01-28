#ifndef H_RUBIX_CUBE_TEMPLATE
#define H_RUBIX_CUBE_TEMPLATE

#include <fstream>

#include "Rubix_Cube.h"

typedef vector<Rubix_Cube_Grid> Rubix_Cube_Step;

class Rubix_Cube_Template {
	private:
		void _get_moves();
		string _transform(const string &s);
		
	public:
		string project;
		Rubix_Cube_Step steps;
		vector<Rubix_Cube_Moves> moves;
		
		Rubix_Cube_Template();
		~Rubix_Cube_Template();
		
		bool load(const string &name, int step);
		
		bool operator<< (const string &filename);
		bool operator<< (const Rubix_Cube_Moves &m);
};

#endif