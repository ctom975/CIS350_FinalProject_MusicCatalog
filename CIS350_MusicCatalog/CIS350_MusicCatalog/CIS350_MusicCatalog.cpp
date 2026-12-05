// ======================================================================
// CIS-350-001 - Final Project: Symphony Instrument and Music Catalog
// Made by: Cody, Christian, Angela
// Dataset: https://www.upf.edu/web/mtg/irmas
// Date: 2026-10-31
// ======================================================================

#include <iostream>
#include <fstream>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <string>
#include <numeric>

#include "Excerpt.h"
#include "AVLTree.h"
#include "HashMap.h"
#include "Timer.h"
#include "Logger.h"
#include "TableGenerator.h"

using namespace std;
using namespace filesystem;

// ==================================
//      PROGRAM PARAMETERS
// ==================================
bool DISPLAY_RESULTS = true;          // Set tot true to display test results after each instrument test
bool LOG_REPORTS = false;              // If true, will log each search report to a file in a specified directory (see below)

const string LOG_DIR = "../test_reports";   // Relative path to the directory where log reports will be created at. LOG_REPORTS must be true.

// ==================================

// Dataset paths
const unordered_map<int, path> DATASETS = {
    { 100, path("../../Datasets/CSVs/irmas_dataset_100.csv") },
    { 250, path("../../Datasets/CSVs/irmas_dataset_250.csv") },
    { 500, path("../../Datasets/CSVs/irmas_dataset_500.csv") },
    { 1000, path("../../Datasets/CSVs/irmas_dataset_1000.csv") },
    { 2000, path("../../Datasets/CSVs/irmas_dataset_2000.csv") },
    { 2874, path("../../Datasets/CSVs/irmas_dataset_full.csv") }
};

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

string trim(string str)
{
    // Trim trailing whitespace (1st non whitespace char from end -> end)
    str.erase(str.find_last_not_of(" \t\n\r\f\v") + 1);

    // Trim leading whitespace (start -> 1st non whitespace char from start [exclusive])
    str.erase(0, str.find_first_not_of(" \t\n\r\f\v"));
    return str;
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
        cerr << "Error: Could not open file \'" << canonical(dataset).string() << "\'\n";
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

void run_algo(const vector<Excerpt>& excerpts, const bool run_avl, const bool results = DISPLAY_RESULTS, const bool reports = LOG_REPORTS)
{
    // Update flags if passed
    DISPLAY_RESULTS = results;
    LOG_REPORTS = reports;

    vector<string> search_logs;
    Logger logger(LOG_DIR, (run_avl ? "avl-test-report" : "hash-test-report"));

    // Format title for table
    string title = run_avl ? "AVL" : "Hash Map";
    title += " Test Results : " + to_string(excerpts.size()) + " Excerpts";

    // Make Table for displaying results
    TableGenerator table({
        "Instrument Code",
        "Input Size",
        "Filtered Size",
        "Searches Passed",
        "Searches Failed",
        "Average Search Time (ms)",
        "Total Time (ms)"
    }, title);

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

        // Add results to table
        table.add_row({
            inst_code,
            to_string(excerpts.size()),
            to_string(filtered.size()),
            to_string(res.searches_passed),
            to_string(res.searches_failed),
            to_string(avg_search_time),
            to_string(total_time)
        });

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

    // Print the table
    table.print();
    
}

int menu_choice(const vector<string>& options, const string& prompt, bool exit = false)
{
    // ============================================
    //                   Menu
    // ============================================
    do
    {
        // Display menu options
        cout << prompt << '\n';
        for (int i = 0; i < options.size(); i++)
        {
            cout << "\t" << i+1 << ". " << options[i] << '\n';
        }
        if (exit)
        {
            cout << "\t0. Exit\n";
        }
        cout << "\nEnter a number to make a choice\n";
        cout << "> ";

        // Get input
        string input;
        if (getline(cin, input))
        {
            input = trim(input);

            // Validate
            // Assuming less than 10 options, So only first char matters
            if (input.length() == 1 && isdigit(input[0]))
            {
                // Valid input. Ensure its within range
                int choice = stoi(input);
                if (choice >= (exit ? 0 : 1) && choice <= options.size())
                {
                    // Valid choice
                    return choice;
                }
            }
        }

            // Invalid input. If any of the above fails, we go here and loop
            cerr << "[!] Please enter an integer between 0 and " << options.size() << "\n\n";
    }
    while (true);
}

string menu_input(const string& prompt, const bool exit_on_empty = false)
{
    do
    {
        cout << prompt << '\n';
        cout << "> ";

        // Get input
        string txt;
        getline(cin, txt);

        if (!txt.empty() || exit_on_empty)
        {
            // Trim whitespace
            return trim(txt);
        }

        // Invalid input
        cerr << "[!] Text input is required to proceed!\n\n";

    } while (true);
}

string menu_get_codes()
{
    cout << "\n[?] Enter the instrument codes for the Excerpt. Leave blank to exit.\n";

    // Display all valid instrument codes
    cout << "    Valid instrument codes: ";
    for (const auto& pair : INSTRUMENTS)
    {
        string inst_code = pair.first;
        cout << inst_code;

        // Add comma if not the last key
        if (INSTRUMENTS.find(inst_code) != INSTRUMENTS.end())
        {
            cout << ", ";
        }
    }

    cout << "\n> ";

    // Get input
    string txt;
    getline(cin, txt);

    // Trim whitespace
    return trim(txt);
}

vector<Excerpt> extend_excerpts(const vector<Excerpt>& input, const vector<Excerpt>& extension)
{
    vector<Excerpt> filtered;

    // Use seen unordered set to prevent duplicates
    unordered_set<string> seen; // ~O(1) average

    // Add Excerpts from extension to filtered
    for (const auto& e : extension)
    {
        if (!seen.contains(e.get_name()))
        {
            // Not seen yet. Add it
            filtered.push_back(e);
        }

        // Mark as seen
        seen.insert(e.get_name());
    }

    // Add all Excerpts from input to filtered. Skip any have a name that has already been seen
    for (const auto& e : input)
    {
        if (!seen.contains(e.get_name()))
        {
            // Not seen yet. Add it
            filtered.push_back(e);
        }

        // Mark as seen
        seen.insert(e.get_name());
    }

    return filtered;
}

int main()
{
    const vector<int> sizes = { 100, 250, 500, 1000, 2000, 2874 };
    
    // Create a list for user-created Excerpts
    vector<Excerpt> custom_excerpts = {};
    vector<Excerpt> excerpts;

    // Main program loop
    while (true)
    {
        // Get which part of the program to execute
        int choice = menu_choice({
            "Run All Benchmarks",
            "Run a Benchmark",
            "Add a New Excerpt",
            "Show All Custom Excerpts",
            "Clear Custom Excerpts"
        }, "[?] What would you like to do?", true);

        bool use_avl, results, reports;
        bool dupe_name = false;
        int size;
        string ex_name;
        vector<string> ex_codes;
        TableGenerator table({ "Excerpt Name", "Instrument Codes" }, "Custom Excerpts");
        switch (choice)
        {
            case 1:
                // Run all benchmarks
                
                // Get which input size to use
                cout << '\n';
                size = sizes[menu_choice({
                    to_string(100 + custom_excerpts.size()),
                    to_string(250 + custom_excerpts.size()),
                    to_string(500 + custom_excerpts.size()),
                    to_string(1000 + custom_excerpts.size()),
                    to_string(2000 + custom_excerpts.size()),
                    to_string(2874 + custom_excerpts.size())
                }, "[?] How many Excerpts do you want to benchmark?") - 1];

                // Get whether to display results after each instrument search
                cout << '\n';
                results = menu_choice({ "Yes", "No" }, "[?] Display results after each set of instrument searches?") == 1 ? true : false;

                // Get whether to log results to a file
                cout << '\n';
                reports = menu_choice({ "Yes", "No" }, "[?] Log benchmark results to a file?") == 1 ? true : false;

                // Create vector and extend it with any custom Excerpts created
                excerpts = build_excerpts(DATASETS.at(size));
                excerpts = extend_excerpts(excerpts, custom_excerpts);

                // Log results, but dont display them
                cout << '\n';
                run_algo(excerpts, true, results, reports);
                run_algo(excerpts, false, results, reports);

                cout << '\n';
                break;

            case 2:
                // Run a Benchmark
            
                // Get which data structure to use: AVL or Hash
                cout << '\n';
                use_avl = menu_choice({ "AVL", "Hash Map" }, "[?] Which data structure do you want to benchmark?") == 1 ? true : false;

                // Get which input size to use
                cout << '\n';
                size = sizes[menu_choice({
                    to_string(100 + custom_excerpts.size()),
                    to_string(250 + custom_excerpts.size()),
                    to_string(500 + custom_excerpts.size()),
                    to_string(1000 + custom_excerpts.size()),
                    to_string(2000 + custom_excerpts.size()),
                    to_string(2874 + custom_excerpts.size())
                }, "[?] How many Excerpts do you want to benchmark?") - 1];

                // Get whether to display results after each instrument search
                cout << '\n';
                results = menu_choice({ "Yes", "No" }, "[?] Display results after each set of instrument searches?") == 1 ? true : false;

                // Get whether to log results to a file
                cout << '\n';
                reports = menu_choice({ "Yes", "No" }, "[?] Log benchmark results to a file?") == 1 ? true : false;

                // Create vector and extend it with any custom Excerpts created
                excerpts = build_excerpts(DATASETS.at(size));
                excerpts = extend_excerpts(excerpts, custom_excerpts);

                // Run benchmark
                // Display results, but dont log them
                cout << '\n';
                run_algo(excerpts, use_avl, results, reports);
                break;

            case 3:
                // Add a new Excerpt
                
                // Get the name of the excerpt
                ex_name = menu_input("\n[?] Enter the name for the Excerpt.");

                // Check if Excerpt with same name already exists in custom excerpts
                for (const auto& e : custom_excerpts)
                {
                    if (e.get_name() == ex_name)
                    {
                        dupe_name = true;
                        break;
                    }
                }
                if (dupe_name)
                {
                    cerr << "[!] A custom Excerpt already exists with that name!\n\n";
                    break;
                }

                // Get instrument codes for excerpt
                while (true)
                {
                    string code = menu_get_codes();
                    
                    if (!ex_codes.empty() && code.empty())
                    {
                        // If code is empty, then no more codes will be added
                        break;
                    }
                    else if (ex_codes.empty() && code.empty())
                    {
                        // Code is empty, but no instrument codes were passed!
                        cerr << "[!] At least 1 instrument code is required!\n\n";
                        continue;
                    }
                    else if (!INSTRUMENTS.contains(code))
                    {
                        // Code does not exist in INSTRUMENTS, meaning it's not a valid code
                        cerr << "[!] Invalid instrument code.\n\n";
                        continue;
                    }
                    else if (find(ex_codes.begin(), ex_codes.end(), code) != ex_codes.end())
                    {
                        // Code has already been added!
                        cerr << "[!] Code has already been added!\n\n";
                        continue;
                    }

                    // Valid code. Add to list
                    ex_codes.push_back(code);
                }

                // Create the Excerpt and add it to the custom vector
                custom_excerpts.emplace_back(ex_name, ex_codes);
                cout << "\nAdded Excerpt \'" << ex_name << "\' to custom excerpts\n\n";
                break;

            case 4:
                // Show all custom excerpts
                if (custom_excerpts.empty())
                {
                    // No table needed
                    cerr << "[!] No custom excerpts have been created!\n\n";
                    break;
                }

                for (const auto& e : custom_excerpts)
                {
                    string code_txt = "";
                    size_t num_codes = e.get_inst_codes().size();

                    // Format instrument codes as a comma-separated string
                    for (size_t i = 0; i < num_codes; i++)
                    {
                        code_txt += e.get_inst_codes()[i];
                        if (i < num_codes - 1)
                        {
                            code_txt += ", ";
                        }
                    }

                    // Add row to table
                    table.add_row({ e.get_name(), code_txt });
                }

                // Print table
                table.print();

                break;

            case 5:
                // Clear custom excerpts
                
                // Prompt to clear
                if (menu_choice({ "Yes", "No" }, "[?] Are you sure you want to remove all custom excerpts? This action cannot be undone!") == 1)
                {
                    custom_excerpts.clear();
                }

                break;

            case 0:
                // Exit
                return 0;
        }
    }
}
