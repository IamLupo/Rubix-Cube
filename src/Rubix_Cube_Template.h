#ifndef RUBIX_CUBE_TEMPLATE_H
#define RUBIX_CUBE_TEMPLATE_H

#include <fstream>

#include "Rubix_Cube.h"

typedef std::vector<Rubix_Cube_Grid> Rubix_Cube_Step;

class Rubix_Cube_Template
{
	private:
		void _get_moves();
		std::string _transform(const std::string &s);
		
	public:
		std::string project;
		Rubix_Cube_Step steps;
		std::vector<Rubix_Cube_Moves> moves;
		
		Rubix_Cube_Template();
		~Rubix_Cube_Template();
		
		bool load(const std::string &name, int step);
		
		bool operator<< (const std::string &filename);
		bool operator<< (const Rubix_Cube_Moves &m);
};

#endif // RUBIX_CUBE_TEMPLATE_H
