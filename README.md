# CIS350_FinalProject_MusicCatalog
Organize audio excerpts based on instrument codes

## Overview

This program demonstrates the performance differences between AVL Trees and Hash Maps in grouping audio excerpts by instrument codes.

## Implementation

The input data consists of separate lists of `Excerpt` objects, generated through the following steps:

- Parse the dataset CSV file to extract excerpt names and associated instrument codes.
- Create Excerpt objects for each row, storing the excerpt name and its list of instrument codes.
- Add all created Excerpt objects to a master list.
- Filter this list to create a subset that includes only excerpts containing a specific instrument code.
- Pass the filtered list, along with the instrument code and the full excerpts list, into each algorithm function.

Each algorithm performs the following tasks:

- Initializes a data structure (AVL Tree or Hash Map) with the filtered excerpts.
- Conducts searches using names from the full excerpts list, checking whether each search returns a match.
- Logs successful and failed search counts, along with the search time in milliseconds.

Once all searches are complete, the program logs the total execution time and calculates the average search duration.

If enabled, the program prints a test report to the console for each instrument search, including:

- The instrument code used
- Input size and filtered list size
- Number of successful and failed searches
- Average search time and total runtime in milliseconds

Additionally, if enabled, a CSV file is written in the ["test_reports"](./CIS350_MusicCatalog/test_reports/) directory containing statistics for all instrument codes.

After the end of each benchmark, a table is displayed, displaying the results from all test reports for the current benchmark.

## Installation

To install and run this program, first clone or download this repository. From here, there are multiple ways to execute this program:

### Windows - Visual Studio (Recommended)

On Windows, open up this project in Visual Studio using the `CIS350_MusicCatalog.slnx` file. Once done, run the program using the `Start without Debugging` button at the top (Look for the green triangle).

### OS Independent - CMake

To compile this program using `CMake`, first make sure your system has **CMake v3.10 or higher** installed on your system.

On Windows, you can download CMake from [their website](https://cmake.org/). On Linux, you can install it from your distribution's repository.

To build an executable for the progam, run the following commands based on your operating system:

#### Windows

```ps
cd path\to\CIS350_MusicCatalog\CIS350_MusicCatalog
mkdir build
cd build
cmake ..
cmake --build .
.\Debug\cis350_musiccatalog.exe
```

#### Linux

```sh
cd /path/to/CIS350_MusicCatalog/CIS350_MusicCatalog
mkdir build
cd build
cmake ..
make
./cis350_musiccatalog
```

## Usage

After running the program, you will be presented with a menu:

<img src="./imgs/main_menu.png" width=50%>

- **"Run All Benchmarks"** will run benchmarks for both the AVL Tree and Hash Map implementation.
- **"Run a Benchmark"** will run either the AVL Tree or Hash Map benchmark.
- **"Add a New Excerpt"** allows creating custom Excerpts to benchmark with. They will be added to a separate list that will be merged when a benchmark is executed.
  - In case of Excerpts with a duplicate name as one in the dataset, custom Excerpts are prioritized, skipping the Excerpt from the dataset.
- **"Show All Custom Excerpts"** lists all custom excerpts in a table.
- **"Clear Custom Excerpts"** will delete all Excerpts in the custom list. <u><i>This action is irreversible!</i></u>
- **"Exit"** will exit the program.


## Dataset Format & Modifications

The dataset used in this project was originally formatted as folders with audio excerpts in the WAV format, and text files for each excerpt with a unique code representing different instruments:

| Code | Instrument          |
|------|---------------------|
| cel  | cello               |
| cla  | clarinet            |
| flu  | flute               |
| gac  | acoustic guitar     |
| gel  | electric guitar     |
| org  | organ               |
| pia  | piano               |
| sax  | saxophone           |
| tru  | trumpet             |
| vio  | violin              |
| voi  | human singing voice |

The dataset was modified to remove the WAV audio excerpts, and combine all text files into individual CSV files based on the following input sizes:

- 100
- 250
- 500
- 1000
- 2000
- Full (2874)

Additionally, filtering was applied to the names of each file to replace cases of ", " with an underscore (_).

## Acknowledgements

The dataset used in this project ([IRMAS](https://www.upf.edu/web/mtg/irmas)) was created by Juan J. Bosch, Ferdinand Fuhrmann, Perfecto Herrera, and is licensed under [Creative Commons Attribution-NonCommercial-ShareAlike 3.0 Unported](https://creativecommons.org/licenses/by-nc-sa/3.0/).

```
Bosch, J. J., Janer, J., Fuhrmann, F., & Herrera, P. “A Comparison of Sound Segregation Techniques for Predominant Instrument Recognition in Musical Audio Signals”, in Proc. ISMIR (pp. 559-564), 2012
```

## Licence

The CSV dataset transformations, test reports, and results are licensed under the same terms as the IRMAS dataset they derived from (CC-BY-NC-SA 3.0). See [LICENSE](./LICENSE) for more information.