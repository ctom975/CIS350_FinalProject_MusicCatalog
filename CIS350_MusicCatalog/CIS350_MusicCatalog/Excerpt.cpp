#include "Excerpt.h"

// Constructor
Excerpt::Excerpt()
{

}

Excerpt::Excerpt(string n, vector<string> ic)
{
	// Complexities:
	// - Time: O(n)
	name = n;
	inst_codes = ic; // Copies each item in ic to inst_codes --> O(n)
}

// Getters
string Excerpt::get_name() const
{
	// Complexities:
	// - Time: O(1)
	return name;
}
vector<string> Excerpt::get_inst_codes() const
{
	// Complexities:
	// - Time: O(n)
	return inst_codes; // Copies all items from inst_codes
}

// Utilities
bool Excerpt::has_inst_code(string inst_code) const
{
	// Complexities:
	// - Time: O(n)

	// Check if the inst_codes vector contains an inst_code
	vector<string> ics = get_inst_codes(); // O(n)
	auto itr = find(ics.begin(), ics.end(), inst_code); // O(n) because it compares each value in the vector with a string

	// If the iterator reaches the end, no result was found
	return (itr == ics.end()) ? false : true; // O(1)
}