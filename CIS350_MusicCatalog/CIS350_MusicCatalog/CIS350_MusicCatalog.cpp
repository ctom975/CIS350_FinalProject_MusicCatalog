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

// ==================================
//      PROGRAM PARAMETERS
// ==================================
const bool DISPLAY_RESULTS = true;          // Set tot true to display test results after each instrument test
const bool LOG_REPORTS = false;              // If true, will log each search report to a file in a specified directory (see below)

const string LOG_DIR = "../test_reports";   // Relative path to the directory where log reports will be created at. LOG_REPORTS must be true.

// ==================================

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

// Result structure for each algorithm implmentation to store important information
struct Result
{
    size_t searches_passed = 0;
    size_t searches_failed = 0;
    
    // Vector to store elasped time (in ms) for each search
    vector<double> search_times;
};

vector<string> split_str(string s, char delim)
{
    // Complexities:
    // - Time: O(n^2)

    vector<string> split; // O(1) since its empty
    size_t substr_start;
    size_t substr_end = 0;

    // Get the start of the substring by finding the first non-delimiter character
    while ((substr_start = s.find_first_not_of(delim, substr_end)) != string::npos) // Worst case: Last char is the only non-delim --> O(n)
    {
        // Find the next instance of the delimiter to get the end of the substring.
        substr_end = s.find(delim, substr_start); // Worst case: delim char at end of string --> O(n)

        // Add the substring, from the start to delimiter, to the vector.
        string substr = s.substr(substr_start, substr_end - substr_start); // O(n)

        if (!substr.empty())
        {
            split.push_back(substr); // Adding item to end of vector = O(n)
        }
    }

    return split;
}

vector<Excerpt> build_excerpts(const path& dataset)
{
    // Complexities:
    // - Time: O(n * m)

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
    while (getline(file, text_line)) // O(n*m), n=# lines, m=# chars each line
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
        size_t pos = text_line.find(delim); // O(m)

        if (pos == string::npos)
        {
            // Line doesn't contain delimiter, so it is malformed.
            continue;
        }
        
        string ex_name = text_line.substr(0, pos); // O(m)

        // Get instrument codes
        string ex_codes_str = text_line.substr(pos + 1);
        vector<string> ex_codes;

        if (ex_codes_str.find(delim) == string::npos && !ex_codes_str.empty()) // O(m)
        {
            // Only 1 instrument code found.
            ex_codes.push_back(ex_codes_str); // O(n)
        }
        else
        {
            // Multiple instrument codes found.
            // Remove quotes from start and end
            ex_codes_str = ex_codes_str.substr(1, ex_codes_str.length() - 2); // O(m)
            ex_codes = split_str(ex_codes_str, delim);
        }
            
        //Create Excerpt and add to vector
        excerpts.emplace_back(ex_name, ex_codes); // O(n)
    }

    file.close();
    return excerpts;
}

vector<Excerpt> get_excerpts_with_instrument(const string inst_code, const vector<Excerpt> excerpts)
{
    // Complexities:
    // - Time: O(n^2)

    // List of all excerpts that contain a certain instrument code
    vector<Excerpt> filtered_excerpts;

    // Iterate through all excerpts in the list
    for (const Excerpt& e : excerpts) // O(n)
    {
        // If an excerpt has a specified instrument code, add it to the filtered list
        if (e.has_inst_code(inst_code))
        {
            filtered_excerpts.push_back(e); // O(n)
        }
    }

    return filtered_excerpts; // O(n)
}

Result avl_implementation(const string& inst_code, const vector<Excerpt>& excerpts, const vector<Excerpt>& filtered)
{
    // Complexities (Ignoring Timer functions):
    // - Time: O(n log n)

    Result res;

    // Create AVL Tree
    AVLTree avl;
    for (const Excerpt& e : filtered) // O(n)
    {
        // Add each excerpt to the avl tree
        avl.add_node(e.get_name()); // O(log n)
    }

    for (const Excerpt& e : excerpts) // O(n)
    {
        // Search for every excerpt name in the AVL Tree
        string ex_name = e.get_name(); // O(1)

        if (avl.is_empty()) // O(1)
        {
            break;
        }

        // Individual search timer
        Timer search_timer;

        // Find the node wth the excerpt name
        if (!avl.contains(ex_name)) // O(log n)
        {
            // AVL tree does not contain a node with the excerpt name
            res.searches_failed++;
            res.search_times.push_back(search_timer.elapsed_milliseconds());
            continue;
        }

        // Node was found with excerpt name in the tree
        res.searches_passed++;
        res.search_times.push_back(search_timer.elapsed_milliseconds());
    }

    return res;
}

Result hash_implementation(const string& inst_code, const vector<Excerpt>& excerpts, const vector<Excerpt>& filtered)
{
    // Complexities (Ignoring Timer functions):
    // - Time: ~O(n) on average
    
    Result res;

    // Create hash map
    HashMap map;

    // Add each excerpt to the hash map as pairs.
    // For each pair, keys are the names of the Excerpts, and values are the excerpt objects
    for (const Excerpt& e : filtered) // O(n)
    {
        map.set(e.get_name(), e); // O(1)
    }

    for (const Excerpt& e : excerpts) // O(n)
    {
        // Search for every excerpt name in the Hash Map
        string ex_name = e.get_name(); // O(1)

        if (map.size() == 0) // ~O(1)
        {
            break;
        }

        // Individual search timer
        Timer search_timer;

        // Get the key-value pair of a name, if it exists
        if (!map.contains(ex_name)) // ~O(1)
        {
            // Hash Map does not contain a pair with the excerpt name as the key
            res.searches_failed++;
            res.search_times.push_back(search_timer.elapsed_milliseconds());
            continue;
        }

        // A pair, with the excerpt name as the key, was found
        res.searches_passed++;
        res.search_times.push_back(search_timer.elapsed_milliseconds());
    }

    return res;
}

void run_algo(const vector<Excerpt>& excerpts, const bool run_avl)
{
    vector<string> search_logs;
    Logger logger(LOG_DIR, (run_avl ? "avl-test-report" : "hash-test-report"));

    cout << "Running " << (run_avl ? "AVL" : "Hash") << " implmentation...\n";

    // Iterate through all key-value pairs in the INSTRUMENTS map
    // This will be to create a Hash Map for every type of instrument code
    for (auto const& pair : INSTRUMENTS)
    {
        // Start the timer for all searches for a given instrument
        Timer total_timer;

        // Get instrument code
        string inst_code = pair.first;

        // Create a vector with only the Excerpts that contain the specified instrument code
        vector<Excerpt> filtered = get_excerpts_with_instrument(inst_code, excerpts);

        // Run the hash implmentation
        Result res = run_avl ? avl_implementation(inst_code, excerpts, filtered) : hash_implementation(inst_code, excerpts, filtered);

        // Get the total time elasped (in ms) for all seaches, if any searches occurred.
        double total_time = 0.0;

        // Calculate the average time it took to perform each search, if any searches occurred.
        double avg_search_time = 0.0;
        if (!res.search_times.empty())
        {
            total_time = total_timer.elapsed_milliseconds();
            avg_search_time = accumulate(res.search_times.begin(), res.search_times.end(), 0.0) / res.search_times.size();
        }

        // Log search reports to a file if set
        if (LOG_REPORTS && !LOG_DIR.empty())
        {
            const string line = format("{},{},{},{},{},{},{}",
                inst_code, excerpts.size(), filtered.size(),
                res.searches_passed, res.searches_failed,
                avg_search_time, total_time);

            search_logs.push_back(line);
        }

        // Report findings if argument is set
        if (DISPLAY_RESULTS)
        {
            // Display test report output after each instrument test
            cout << "-----------| " << (run_avl ? "AVL" : "Hash") << " Test Report |------------\n";
            cout << "| Instrument: " << inst_code << '\n';
            cout << "| Original Input Size: " << excerpts.size() << '\n';
            cout << "| Filtered Input Size: " << filtered.size() << '\n';
            cout << "| # Searches Passed: " << res.searches_passed << '\n';
            cout << "| # Searches Failed: " << res.searches_failed << '\n';

            if (res.search_times.empty())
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
}

int main()
{
    path dataset = "../../Datasets/CSVs/irmas_dataset_full.csv";

    // Create excerpts from the provided dataset
    vector<Excerpt> excerpts = build_excerpts(dataset);

    // Run AVL & Hash algorithms
    run_algo(excerpts, true);
    run_algo(excerpts, false);
}
