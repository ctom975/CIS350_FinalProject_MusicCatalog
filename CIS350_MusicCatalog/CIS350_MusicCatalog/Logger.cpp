#include "Logger.h"

// Constructor
Logger::Logger(string dir = "test_reports", string fname = "test-report")
{
	directory = dir;
	file_name = fname;

	// Create directory if it doesn't exist
	make_dir();

	// Get full file path
	get_path();
}

// Getters
path Logger::get_dir() const
{
	return directory;
}

path Logger::get_abs_path()
{
	// Get the absolute path to the directory
	auto abs_dir = canonical(directory);

	// Add the file path to the directory path
	abs_dir = abs_dir / file_path;
	return abs_dir;
}

// File/Dir creation
void Logger::get_path()
{
	// Get the full path for the output file
	string timestamp = gen_timestamp();
	file_path = file_name + '_' + timestamp + ".csv";
}
void Logger::make_dir()
{
	// Check if the directory exists
	try
	{
		filesystem::create_directories(directory);
	}
	catch (filesystem::filesystem_error& e)
	{
		// Failed to make directory. Cannot proceed
		cerr << "Failed to create directory \'" << directory.string() << "\': " << e.what() << '(' << e.code() << ")\n";
		exit(e.code().value());
	}
}

// File IO
void Logger::write(const vector<string>& lines)
{
	// Write data to the output file
	write_to(file_path, lines);
}
void Logger::write_to(const path fpath, const vector<string>& lines)
{
	// Write data to a specific file
	ofstream file(directory / fpath);

	if (!file.is_open())
	{
		// File could not be opened
		cerr << "Failed to create file \'" << fpath.string() << "\'.\n";
		exit(1);
	}

	// Write the header to the csv file
	file << "Instrument Code,Input Size,Filtered Size,Searches Passed,Searches Failed,Average Search Time (ms),Total Time (ms)\n";

	// Write each line to the file
	for (const string& line : lines)
	{
		file << line << '\n';
	}

	file.close();
}

// Utilities
string Logger::gen_timestamp()
{
	// Generate a timestamp to be used as part of the filename
	// Get current time (UTC)
	auto now = chrono::system_clock::now();
	
	// Convert to local timezone, if possible
	try
	{
		auto local = chrono::current_zone()->to_local(now);

		// Format time to YYYYMMDD-HHMMSS
		return format("{:%Y%m%d-%H%M%OS}", local);
	}
	catch (runtime_error& e)
	{
		// Failed to convert to local timezone
		cerr << "Failed to get timestamp: " << e.what() << '\n';
		exit(1);
	}
}