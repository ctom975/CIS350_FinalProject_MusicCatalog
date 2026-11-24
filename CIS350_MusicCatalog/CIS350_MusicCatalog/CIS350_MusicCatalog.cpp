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

#include "Excerpt.h"
#include "AVLTree.h"
#include "HashMap.h"
#include "Logger.h"

using namespace std;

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


const bool DEBUG = false;                   // Set to true for debug messages
const bool TIME_ALGO = false;               // If true, will log the time it takes to execute each search. Disables debug messages.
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

vector<Excerpt> build_excerpts(string file_name)
{
    // Read CSV file (comma-separated)
    // Parse instrument codes (string /w codes separated by commas) to vector<string>
    // Create excerpt for each line except line 1 (header)
    vector<Excerpt> excerpts;
    ifstream file(file_name);
    string text_line;
    char delim = ',';

    // Ensure file is open
    if (!file.is_open())
    {
        cerr << "Error: Could not open file \'" << file_name << "\'\n";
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

vector<Excerpt> get_excerpts_with_instrument(string inst_code, vector<Excerpt> excerpts)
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

void avl_implementation(string file_name)
{
    // TODO: Add way to calculate time for each search and entire algorithm.
    vector<Excerpt> excerpts = build_excerpts(file_name);

    // Only used if logging is enabled!
    vector<string> search_logs; 
    Logger logger(LOG_DIR, "avl-test-report");

    // Iterate through all key-value pairs in the INSTRUMENTS map
    // This will be to create an AVL Tree for every type of instrument code
    for (auto const& pair : INSTRUMENTS)
    {
        size_t searches_passed = 0;
        size_t searches_failed = 0;

        // Get instrument code
        string inst_code = pair.first;

        cout << "Testing AVL Implementation with Instrument: " << inst_code << '\n';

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
                if (DEBUG && !TIME_ALGO)
                {
                    cerr << "> Error: Tree is empty!\n";
                }
                break;
            }

            // Find the node wth the excerpt name
            if (DEBUG && !TIME_ALGO)
            {
                cout << "> Searching for node with name \'" << ex_name << "\'...\n";
            }

            if (!avl.contains(ex_name))
            {
                // AVL tree does not contain a node with the excerpt name
                if (DEBUG && !TIME_ALGO)
                {
                    cout << ">> X Failed to find node with name \'" << ex_name << "\'!\n";
                }
                searches_failed++;
                continue;
            }

            // Node was found with excerpt name in the tree
            if (DEBUG && !TIME_ALGO)
            {
                cout << ">> O Found node with name \'" << ex_name << "\'!\n";
            }
            searches_passed++;
        }

        // Log search reports to a file if set
        if (LOG_REPORTS && !LOG_DIR.empty())
        {
            // TODO: Add 2 more {}'s for logging average search time and total time (in that order)
            const string line = format("{},{},{},{},{}",
                inst_code, excerpts.size(), filtered.size(),
                searches_passed, searches_failed);

            search_logs.push_back(line);
        }

        // Report findings if argument is set
        if (DISPLAY_RESULTS)
        {
            locale::global(locale(""));
            // Display test report output after each instrument test
            cout << "-----------| Test Report |------------\n";
            cout << "| Instrument: " << inst_code << '\n';
            cout << "| Original Input Size: " << excerpts.size() << '\n';
            cout << "| Filtered Input Size: " << filtered.size() << '\n';
            cout << "| # Searches Passed: " << searches_passed << '\n';
            cout << "| # Searches Failed: " << searches_failed << '\n';
            cout << "--------------------------------------\n";
            cout << "\nPress enter to continue...\n";
            cin.get();
        }
    }

    // If logging is enabled, write results to file
    if (LOG_REPORTS && !LOG_DIR.empty())
    {
        logger.write(search_logs);
    }

    return;
}

void hash_implementation(string file_name)
{
    // TODO: Add way to calculate time for each search and entire algorithm.
    vector<Excerpt> excerpts = build_excerpts(file_name);

    // Only used if logging is enabled!
    vector<string> search_logs;
    Logger logger(LOG_DIR, "hash-test-report");

    // Iterate through all key-value pairs in the INSTRUMENTS map
    // This will be to create a Hash Map for every type of instrument code
    for (auto const& pair : INSTRUMENTS)
    {
        size_t searches_passed = 0;
        size_t searches_failed = 0;

        // Get instrument code
        string inst_code = pair.first;

        if (DEBUG && !TIME_ALGO)
        {
            cout << "Testing Hash Map Implementation with Instrument: " << inst_code << '\n';
        }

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
                if (DEBUG && !TIME_ALGO)
                {
                    cerr << "> Error: Hash Map is empty!\n";
                }
                break;
            }

            // Get the key-value pair of a name, if it exists
            if (DEBUG && !TIME_ALGO)
            {
                cout << "> Searching for Excerpt with name \'" << ex_name << "\'...\n";
            }

            if (!map.contains(ex_name))
            {
                // Hash Map does not contain a pair with the excerpt name as the key
                if (DEBUG && !TIME_ALGO)
                {
                    cout << ">> X Failed to find Excerpt with name \'" << ex_name << "\'!\n";
                }
                searches_failed++;
                continue;
            }

            // A pair, with the excerpt name as the key, was found
            if (DEBUG && !TIME_ALGO)
            {
                cout << ">> O Found Excerpt with name \'" << ex_name << "\'!\n";
            }
            searches_passed++;
        }

        // Log search reports to a file if set
        if (LOG_REPORTS && !LOG_DIR.empty())
        {
            // TODO: Add 2 more {}'s for logging average search time and total time (in that order)
            const string line = format("{},{},{},{},{}",
                inst_code, excerpts.size(), filtered.size(),
                searches_passed, searches_failed);

            search_logs.push_back(line);
        }

        // Report findings if argument is set
        if (DISPLAY_RESULTS)
        {
            locale::global(locale(""));
            // Display test report output after each instrument test
            cout << "-----------| Test Report |------------\n";
            cout << "| Instrument: " << inst_code << '\n';
            cout << "| Original Input Size: " << excerpts.size() << '\n';
            cout << "| Filtered Input Size: " << filtered.size() << '\n';
            cout << "| # Searches Passed: " << searches_passed << '\n';
            cout << "| # Searches Failed: " << searches_failed << '\n';
            cout << "--------------------------------------\n";
            cout << "\nPress enter to continue...\n";
            cin.get();
        }
    }

    // If logging is enabled, write results to file
    if (LOG_REPORTS && !LOG_DIR.empty())
    {
        logger.write(search_logs);
    }

    return;
}

int main()
{
    // Uncomment a line below to run an implemnetation using a specific data structure
    //avl_implementation("..\\..\\Datasets\\CSVs\\irmas_dataset_100.csv");   // AVL Trees
    hash_implementation("..\\..\\Datasets\\CSVs\\irmas_dataset_100.csv");  // Hash Map
}
