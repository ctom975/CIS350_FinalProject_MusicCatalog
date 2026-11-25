#pragma once
#include <iostream>
#include <fstream>
#include <chrono>
#include <ctime>
#include <vector>
#include <string>
#include <filesystem>

using namespace std;
using namespace filesystem;

class Logger
{
private:
	path directory;
	path file_path;
	string file_name;
public:
	// Constructor
	Logger(string, string);

	// Getters
	path get_dir() const;
	path get_abs_path();

	// File/Dir creation
	void get_path();
	void make_dir();

	// File IO
	void write(const vector<string>&);
	void write_to(const path, const vector<string>&);

	// Utilities
	string gen_timestamp();
};