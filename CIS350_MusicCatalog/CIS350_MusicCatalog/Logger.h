#pragma once
#include <iostream>
#include <fstream>
#include <chrono>
#include <ctime>
#include <vector>
#include <string>
#include <filesystem>

using namespace std;

class Logger
{
private:
	string directory;
	string file_name;
	string file_path;
public:
	// Constructor
	Logger(string, string);

	// File/Dir creation
	void get_path();
	void make_dir();

	// File IO
	void write(const vector<string>&);
	void write_to(const string, const vector<string>&);

	// Utilities
	string gen_timestamp();
};