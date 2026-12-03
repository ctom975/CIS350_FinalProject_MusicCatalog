#pragma once
#include <vector>
#include <string>
#include <format>
#include <iostream>
#include <iomanip>
#include <numeric>

using namespace std;

class TableGenerator
{
	private:
		string title = "";
		vector<string> headers;
		vector<vector<string>> data;
		vector<size_t> widths;

	public:
		TableGenerator(const vector<string>&, const string& = "");
		void add_row(const vector<string>&);
		void print(const int = 10) const;
};