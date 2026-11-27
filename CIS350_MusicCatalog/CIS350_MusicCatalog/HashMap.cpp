#include "HashMap.h"
#include "Excerpt.h"

// Constructor
HashMap::HashMap()
{

}

// Getters
// Optional since key-value pair might not exist, therefore no Excerpt
optional<Excerpt> HashMap::get(string key)
{
	// Complexities:
	// - Time: ~O(1) average

	// Find the key-value pair of a given key in the map
	if (map.contains(key)) // ~O(1)
	{
		// Pair was found. Return value (Excerpt)
		return map[key]; // ~O(1)
	}
	else
	{
		// No pair found. Pair does not exist
		return nullopt;
	}
}

// Setters
void HashMap::set(string key, Excerpt val)
{
	// Complexities:
	// - Time: ~O(1) average

	map[key] = val;
}

// Utiltiies
bool HashMap::contains(string key) const
{
	// Complexities:
	// - Time: ~O(1) average

	// Check if the map contains a key-value pair with the specified key
	return map.contains(key);
}
size_t HashMap::size() const
{
	// Complexities:
	// - Time: ~O(1) average

	// Get the number of entries in the map
	return map.size();
}
void HashMap::clear()
{
	// Complexities:
	// - Time: ~O(1) average

	// Remove all entries from the map
	map.clear();
}