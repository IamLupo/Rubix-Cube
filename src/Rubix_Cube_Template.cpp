#include <iostream>
#include <sstream>
#include <algorithm>
#include <algorithm>
#include <cctype>

#include "Rubix_Cube_Template.h"

using namespace std;

Rubix_Cube_Template::Rubix_Cube_Template()
{

}

Rubix_Cube_Template::~Rubix_Cube_Template()
{
	
}

/*
	Load Project step
*/
bool Rubix_Cube_Template::load(const string& name, int step)
{
	int i = 1;
	
	// Empty template steps
	steps = {};
	project = "../data/templates/" + name + "/" + to_string(step) + "/";
	
	//Load Templates
	while((*this) << project + to_string(i) + ".template")
		i++;
	
	// Read moves file
	_get_moves();

	return true;
}

void Rubix_Cube_Template::_get_moves()
{
	string line;
	Rubix_Cube_Moves move;
	stringstream streamline;
	ifstream f_moves(project + "moves.txt");
	
	//Init
	moves.clear(); // Remove Template moves
	
	if(f_moves.good())
	{
		while(getline(f_moves, line))
		{
			//Make steam
			streamline.clear();
			streamline << line;
			
			// Empty move list
			move.clear();
			
			//Filter data
			while(getline(streamline, line, ','))
				move.push_back(Rubix_Cube::to_turn(_transform(line)));
			
			// Save
			moves.push_back(move);
			
			//Debug
			//cout << draw(move) << endl;
		}
		
		f_moves.close();
	}
}

string Rubix_Cube_Template::_transform(const string& s)
{
    string r = s;

    // Trim front
    r.erase(
        r.begin(),
        std::find_if(
            r.begin(),
            r.end(),
            [](unsigned char ch) {
                return !std::isspace(ch);
            }
        )
    );

    // Trim back
    r.erase(
        std::find_if(
            r.rbegin(),
            r.rend(),
            [](unsigned char ch) {
                return !std::isspace(ch);
            }
        ).base(),
        r.end()
    );

    // To upper
    std::transform(
        r.begin(),
        r.end(),
        r.begin(),
        [](unsigned char c) {
            return std::toupper(c);
        }
    );

    return r;
}

/*
	Read template file
*/
bool Rubix_Cube_Template::operator<< (const string& filename)
{
	string line;
	ifstream f_template(filename);
	Rubix_Cube_Grid g;
	
	if(f_template.good()) {
		//Read file
		while(getline(f_template, line, ','))
			g.push_back(Rubix_Cube::to_color(_transform(line)));
		
		//When we generate a valid grid
		if(g.size() == 54) {
			// Save template
			steps.push_back(g);
			
			//Debug
			//Rubix_Cube rc(g);
			//rc.Draw();
			
			return true;
		}
		
		f_template.close();
	}
	
	return false;
}

/*
	Save move
*/
bool Rubix_Cube_Template::operator<< (const Rubix_Cube_Moves& _moves)
{
	ofstream f_moves;

	//Check move exist already
	auto it = find(moves.begin(), moves.end(), _moves);
	if(it == moves.end()) {
		moves.push_back(_moves);
		
		f_moves.open(project + "moves.txt", ios::out | ios::app);
		
		// Write move to file
		f_moves << draw(_moves) << endl;
		
		f_moves.close();
	}
	
	//Debug
	//cout << draw(_moves) << endl;

	return true;
}
