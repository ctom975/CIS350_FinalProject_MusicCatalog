// ======================================================================
// CIS-350-001 - Final Project: Symphony Instrument and Music Catalog
// Made by: Cody, Christian, Angela
// Dataset: https://www.upf.edu/web/mtg/irmas
// Date: 2026-10-31
// ======================================================================

#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <string>
#include <numeric>

#include "Excerpt.h"
#include "AVLTree.h"
#include "HashMap.h"
#include "Timer.h"
#include "Logger.h"

using namespace std;
using namespace filesystem;

// Instrument Code -> Instrument Key
const unordered_map<string, string> INSTRUMENTS = {
    { "cel", "Cello" },
    { "cla", "Clarinet" },
    { "flu", "Flute" },
    { "gac", "Acoustic Guitar" },
    { "gel", "Electric Guitar" },
    { "org", "Organ" },
    { "pia", "Piano" },
    { "sax", "Saxophone" },
    { "tru", "Trumpet" },
    { "vio", "Violin" },
    { "voi", "Human Singing Voice" }
};


const bool DISPLAY_RESULTS = true;          // Set tot true to display test results after each instrument test
const bool LOG_REPORTS = true;              // If true, will log each search report to a file in a specified directory (see below)

const string LOG_DIR = "../test_reports";   // Relative path to the directory where log reports will be created at. LOG_REPORTS must be true.

vector<string> split_str(string s, char delim)
{
    vector<string> split;
    size_t substr_start;
    size_t substr_end = 0;

    // Get the start of the substring by finding the first non-delimiter character
    while ((substr_start = s.find_first_not_of(delim, substr_end)) != string::npos)
    {
        // Find the next instance of the delimiter to get the end of the substring.
        substr_end = s.find(delim, substr_start);

        // Add the substring, from the start to delimiter, to the vector.
        string substr = s.substr(substr_start, substr_end - substr_start);

        if (!substr.empty())
        {
            split.push_back(substr);
        }
    }

    return split;
}

vector<Excerpt> build_excerpts(const path& dataset)
{
    // Read CSV file (comma-separated)
    // Parse instrument codes (string /w codes separated by commas) to vector<string>
    // Create excerpt for each line except line 1 (header)
    vector<Excerpt> excerpts;
    ifstream file(dataset);
    string text_line;
    char delim = ',';

    // Ensure file is open
    if (!file.is_open())
    {
        cerr << "Error: Could not open file \'" << absolute(dataset).string() << "\'\n";
        return excerpts;
    }

    // File exists
    bool first_line = true;
    while (getline(file, text_line))
    {
        // Read each line

        if (first_line)
        {
            // Skip first line as it contains the header, not data.
            first_line = false;
            continue;
        }

        if (text_line.empty())
        {
            // Skip any empty line
            continue;
        }

        // Get excerpt name
        size_t pos = text_line.find(delim);

        if (pos == string::npos)
        {
            // Line doesn't contain delimiter, so it is malformed.
            continue;
        }
        
        string ex_name = text_line.substr(0, pos);

        // Get instrument codes
        string ex_codes_str = text_line.substr(pos + 1);
        vector<string> ex_codes;

        if (ex_codes_str.find(delim) == string::npos && !ex_codes_str.empty())
        {
            // Only 1 instrument code found.
            ex_codes.push_back(ex_codes_str);
        }
        else
        {
            // Multiple instrument codes found.
            // Remove quotes from start and end
            ex_codes_str = ex_codes_str.substr(1, ex_codes_str.length() - 2);
            ex_codes = split_str(ex_codes_str, delim);
        }
            
        //Create Excerpt and add to vector
        excerpts.emplace_back(ex_name, ex_codes);
    }

    file.close();
    return excerpts;
}

vector<Excerpt> get_excerpts_with_instrument(const string inst_code, const vector<Excerpt> excerpts)
{
    // List of all excerpts that contain a certain instrument code
    vector<Excerpt> filtered_excerpts;

    // Iterate through all excerpts in the list
    for (const Excerpt& e : excerpts)
    {
        // If an excerpt has a specified instrument code, add it to the filtered list
        if (e.has_inst_code(inst_code))
        {
            filtered_excerpts.push_back(e);
        }
    }

    return filtered_excerpts;
}

void avl_implementation(const path dataset)
{
    vector<Excerpt> excerpts = build_excerpts(dataset);

    // Only used if logging is enabled!
    vector<string> search_logs; 
    Logger logger(LOG_DIR, "avl-test-report");

    // Iterate through all key-value pairs in the INSTRUMENTS map
    // This will be to create an AVL Tree for every type of instrument code
    for (auto const& pair : INSTRUMENTS)
    {
        // Start the timer for all searches for a given instrument
        Timer total_timer;

        // Vector to store elasped time (in ms) for each search
        vector<double> search_times;

        size_t searches_passed = 0;
        size_t searches_failed = 0;

        // Get instrument code
        string inst_code = pair.first;

        // Create a vector with only the Excerpts that contain the specified instrument code
        vector<Excerpt> filtered = get_excerpts_with_instrument(inst_code, excerpts);

        // Create AVL Tree
        AVLTree avl;
        for (const Excerpt& e : filtered)
        {
            // Add each excerpt to the avl tree
            avl.add_node(e.get_name());
        }

        for (const Excerpt& e : excerpts)
        {
            // Search for every excerpt name in the AVL Tree
            string ex_name = e.get_name();

            if (avl.is_empty())
            {
                break;
            }

            // Individual search timer
            Timer search_timer;

            // Find the node wth the excerpt name
            if (!avl.contains(ex_name))
            {
                // AVL tree does not contain a node with the excerpt name
                searches_failed++;
                search_times.push_back(search_timer.elapsed_milliseconds());
                continue;
            }

            // Node was found with excerpt name in the tree
            searches_passed++;
            search_times.push_back(search_timer.elapsed_milliseconds());
        }

        // Get the total time elasped (in ms) for all seaches
        double total_time = total_timer.elapsed_milliseconds();

        // Calculate the average time it took to perform each search, if any searches occurred.
        double avg_search_time = 0.0;
        if (!search_times.empty())
        {
            avg_search_time = accumulate(search_times.begin(), search_times.end(), 0.0) / search_times.size();
        }

        // Log search reports to a file if set
        if (LOG_REPORTS && !LOG_DIR.empty())
        {
            const string line = format("{},{},{},{},{},{},{}",
                inst_code, excerpts.size(), filtered.size(),
                searches_passed, searches_failed,
                avg_search_time, total_time);

            search_logs.push_back(line);
        }

        // Report findings if argument is set
        if (DISPLAY_RESULTS)
        {
            // Display test report output after each instrument test
            cout << "-----------| AVL Test Report |------------\n";
            cout << "| Instrument: " << inst_code << '\n';
            cout << "| Original Input Size: " << excerpts.size() << '\n';
            cout << "| Filtered Input Size: " << filtered.size() << '\n';
            cout << "| # Searches Passed: " << searches_passed << '\n';
            cout << "| # Searches Failed: " << searches_failed << '\n';

            if (search_times.empty())
            {
                // No results when no searches were performed
                cout << "| Average Search Time: N/A\n";
                cout << "| Total Time: N/A\n";
            }
            else
            {
                cout << "| Average Search Time: " << avg_search_time << " ms\n";
                cout << "| Total Time: " << total_time << " ms\n";
            }

            cout << "--------------------------------------\n";
            cout << "\nPress enter to continue...\n";
            cin.get();
        }
    }

    // If logging is enabled, write results to file
    if (LOG_REPORTS && !LOG_DIR.empty())
    {
        cout << "Logged test reports to \'" << logger.get_abs_path().string() << "\'\n";
        logger.write(search_logs);
    }

    return;
}

void hash_implementation(const path dataset)
{
    vector<Excerpt> excerpts = build_excerpts(dataset);

    // Only used if logging is enabled!
    vector<string> search_logs;
    Logger logger(LOG_DIR, "hash-test-report");

    // Iterate through all key-value pairs in the INSTRUMENTS map
    // This will be to create a Hash Map for every type of instrument code
    for (auto const& pair : INSTRUMENTS)
    {
        // Start the timer for all searches for a given instrument
        Timer total_timer;

        // Vector to store elasped time (in ms) for each search
        vector<double> search_times;

        size_t searches_passed = 0;
        size_t searches_failed = 0;

        // Get instrument code
        string inst_code = pair.first;

        // Create a vector with only the Excerpts that contain the specified instrument code
        vector<Excerpt> filtered = get_excerpts_with_instrument(inst_code, excerpts);

        // Create hash map
        HashMap map;

        // Add each excerpt to the hash map as pairs.
        // For each pair, keys are the names of the Excerpts, and values are the excerpt objects
        for (const Excerpt& e : filtered)
        {
            map.set(e.get_name(), e);
        }

        for (const Excerpt& e : excerpts)
        {
            // Search for every excerpt name in the Hash Map
            string ex_name = e.get_name();

            if (map.size() == 0)
            {
                break;
            }

            // Individual search timer
            Timer search_timer;

            // Get the key-value pair of a name, if it exists
            if (!map.contains(ex_name))
            {
                // Hash Map does not contain a pair with the excerpt name as the key
                searches_failed++;
                search_times.push_back(search_timer.elapsed_milliseconds());
                continue;
            }

            // A pair, with the excerpt name as the key, was found
            searches_passed++;
            search_times.push_back(search_timer.elapsed_milliseconds());
        }

        // Get the total time elasped (in ms) for all seaches
        double total_time = total_timer.elapsed_milliseconds();

        // Calculate the average time it took to perform each search, if any searches occurred.
        double avg_search_time = 0.0;
        if (!search_times.empty())
        {
            avg_search_time = accumulate(search_times.begin(), search_times.end(), 0.0) / search_times.size();
        }

        // Log search reports to a file if set
        if (LOG_REPORTS && !LOG_DIR.empty())
        {
            const string line = format("{},{},{},{},{},{},{}",
                inst_code, excerpts.size(), filtered.size(),
                searches_passed, searches_failed,
                avg_search_time, total_time);

            search_logs.push_back(line);
        }

        // Report findings if argument is set
        if (DISPLAY_RESULTS)
        {
            // Display test report output after each instrument test
            cout << "-----------| Hash Test Report |------------\n";
            cout << "| Instrument: " << inst_code << '\n';
            cout << "| Original Input Size: " << excerpts.size() << '\n';
            cout << "| Filtered Input Size: " << filtered.size() << '\n';
            cout << "| # Searches Passed: " << searches_passed << '\n';
            cout << "| # Searches Failed: " << searches_failed << '\n';

            if (search_times.empty())
            {
                // No results when no searches were performed
                cout << "| Average Search Time: N/A\n";
                cout << "| Total Time: N/A\n";
            }
            else
            {
                cout << "| Average Search Time: " << avg_search_time << " ms\n";
                cout << "| Total Time: " << total_time << " ms\n";
            }

            cout << "--------------------------------------\n";
            cout << "\nPress enter to continue...\n";
            cin.get();
        }
    }

    // If logging is enabled, write results to file
    if (LOG_REPORTS && !LOG_DIR.empty())
    {
        cout << "Logged test reports to \'" << logger.get_abs_path().string() << "\'\n";
        logger.write(search_logs);
    }

    return;
}

int main()
{
    path dataset_path = "..\\..\\Datasets\\CSVs\\irmas_dataset_full.csv";

    // Uncomment a line below to run an implemnetation using a specific data structure
    avl_implementation(dataset_path);   // AVL Trees
    hash_implementation(dataset_path);  // Hash Map
}
