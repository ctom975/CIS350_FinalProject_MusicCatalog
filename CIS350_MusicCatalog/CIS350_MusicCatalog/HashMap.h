#pragma once
#include <unordered_map>
#include <optional>
#include "Excerpt.h"

using namespace std;
class HashMap
{
	private:
		unordered_map<string, Excerpt> map;
	public:
		// Constructor
		HashMap();

		// Get/Set pairs
		optional<Excerpt> get(string);
		void set(string, Excerpt);

		// Utiltiies
		bool contains(string) const;
		size_t size() const;
		void clear();
};
