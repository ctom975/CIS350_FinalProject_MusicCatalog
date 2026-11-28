#pragma once
#include <string>
#include <vector>
#include <algorithm>

using namespace std;
class Excerpt
{
private:
	string name;
	vector<string> inst_codes;	// Instrument Code(s)

public:
	// Constructor
	Excerpt();
	Excerpt(string, vector<string>);

	// Getters
	string get_name() const;
	vector<string> get_inst_codes() const;

	// Utilities
	bool has_inst_code(string) const;
};