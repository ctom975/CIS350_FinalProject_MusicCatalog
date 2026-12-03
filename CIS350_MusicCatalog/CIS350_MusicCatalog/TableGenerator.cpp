#include "TableGenerator.h"

TableGenerator::TableGenerator(const vector<string>& h, const string& t)
{
	title = t;
	headers = h;

	// Initalize widths vector with zeros. # zeros depends on headers vector size.
	widths.resize(headers.size(), 0);

	// Set column widths based on length of headers
	for (int i = 0; i < headers.size(); i++)
	{
		widths[i] = headers[i].length();
	}
}

void TableGenerator::add_row(const vector<string>& row)
{
	// Add row
	data.push_back(row);

	// Increase number of columns if rows is bigger
	if (widths.size() < row.size())
	{
		widths.resize(row.size(), 0);
	}

	// Update column widths
	for (int i = 0; i < row.size(); i++)
	{
		// Need to convert from size_t to int
		widths[i] = max(static_cast<int>(widths[i]), static_cast<int>(row[i].length()));
	}
}
void TableGenerator::print(const int cell_max_size) const
{
	auto cell = [] (const string & content, size_t width)
	{
		// Lambda function to format a cell in the table
		return format("{:<{}}", content, width);
	};

	// Divider for different parts of the table
	// # Dashes = Width of table = sum(widths) + (2 * # columns) + (# columns + 1), where:
	// -- (2 * # columns) represent the extra spaces for each header
	// -- (# columns + 1) represent the vertical pipes that divide headers
	size_t table_width = accumulate(widths.begin(), widths.end(), 0) + (2 * widths.size()) + widths.size() + 1;
	string txt_div(table_width, '-');

	// Print title, if provided
	if (!title.empty())
	{
		size_t title_l = title.length();

		// Calculate padding for centering the title, if necessary
		size_t title_width = table_width - 2;
		size_t padding = (title_width > title_l) ? (title_width - title_l) : 0;
		size_t left = padding / 2;
		size_t right = padding - left;

		// Create title row
		string txt_title = '|' + string(left, ' ') + title + string(right, ' ') + '|';

		cout << txt_div << '\n';
		cout << txt_title << '\n';
		cout << txt_div << '\n';
	}
	else
	{
		// No title
		cout << txt_div << '\n';
	}

	// Print the header row
	string txt_header = "|";
	for (int i = 0; i < headers.size(); i++)
	{
		txt_header += ' ' + cell(headers[i], widths[i]) + " |";
	}
	cout << txt_header << '\n';

	// Print header separator
	string txt_sep = "|";
	for (const auto& width : widths)
	{
		// Add dashes. +2 for the 2 extra spaces
		txt_sep += string(width + 2, '-') + '|';
	}
	cout << txt_sep << '\n';

	// Print rows of data
	for (const auto& row : data)
	{
		string txt_line = "|";
		for (int i = 0; i < row.size(); i++)
		{
			if (i < widths.size())
			{
				txt_line += ' ' + cell(row[i], widths[i]) + " |";
			}
			else
			{
				// Data item is longer than width. Need to cap it
				txt_line += ' ' + cell(row[i], cell_max_size) + " |";
			}
		}
		cout << txt_line << '\n';
	}

	cout << txt_div << '\n';
}
