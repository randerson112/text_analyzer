# Project Requirements: Parallel Text Analyzer

**Language:** C++17

## 1. Overview

A command line tool that takes a directory of text files, counts word frequencies across all of them, and prints the top N. Worker threads process files in parallel, each keeping a private map that is merged into a main map at the end.

### Goals

- Learn how to use threads to do large work in parallel.
- Learn how to use mutexes and atomics to keep data synchronized between threads.
- Catch and report errors within threads without crashing.

## 2. Expected Behavior

```
text_analyzer <directory> [N]
```

- `<directory>` is the directory to search. It can be absolute or relative to the current working directory.
- `[N]` is an optional integer argument giving the number of most frequent words to list. It defaults to 3.

The program prints the top N most common words in the directory along with their counts, followed by the number of files that were successfully scanned.

### 2.1 Thread Usage

The program scans the directory for text files (`.txt`, no subdirectories) and creates a list of all the paths. A number of worker threads corresponding to the CPU core count is then created. The threads use an atomic index to pull the next file for scanning until there are no files left. Each worker records word frequencies in its own private map. Once a worker is done, it merges its word counts into the main map. The top N words are then printed from this final map along with their frequencies.

### 2.2 Shared Data

The main map is modified by each of the worker threads and therefore needs to be protected with a mutex and lock guard. An atomic index is modified by all threads to pull the next file for scanning.

### 2.3 Errors

If the number of files successfully scanned does not equal the number of text files in the directory, then some have failed, and error messages are printed for those files explaining what went wrong.

If a thread encounters an error while reading a file, it does not contribute that file's partial counts. Scanning a file is all or nothing.

If no errors occurred, the total word count in the map should equal the total number of words in all text files.

### 2.4 Determinism

The program should generate the same counts on every identical run. If any words occur the same number of times, the one that comes first alphabetically is ranked higher.

### 2.5 Example Session

```
text_analyzer my_files
Top 3 words:
1. the: 87
2. and: 72
3. it: 68

10/10 files scanned successfully
```

### 2.6 Example Error

```
text_analyzer my_files 5
Top 5 words:
1. the: 91
2. a: 89
3. and: 85
4. is: 79
5. at: 76

8/10 files scanned successfully
foo.txt: failed to open file
bar.txt: failed to open file
```

## 3. Implementation

### 3.1 Useful Types

- `std::vector<std::filesystem::path>` to list all text file paths (read-only after creation)
- `std::atomic<std::size_t>` for the file index
- `std::unordered_map<std::string, std::size_t>` for word counts
- `std::mutex` to keep word counts thread safe
- `std::lock_guard<std::mutex>` to lock the mutex before merging thread word counts
- `std::filesystem::directory_iterator` to iterate through directory files
- `std::thread::hardware_concurrency` to deduce how many worker threads to create
- `std::ifstream` to scan whitespace-delimited tokens

### 3.2 Components

#### Argument Parser

Parses the command line arguments. Does not know about anything else.

#### Directory Scanner

Ensures the directory is valid. Scans all `.txt` files and returns a vector of paths. Does not know about anything else.

#### Thread Manager

Determines the number of threads to create by taking the minimum of the core count and the number of files. Creates the threads. Owns the main map that the threads merge back into, and gives that map to the Reporter when all threads are done. Also keeps a map of failed files and their reasons for failure, which the workers edit.

#### Text Scanner

Scans a text file for its words and records them in a frequency map. A word is a whitespace-delimited token with trailing punctuation removed. Hyphens and apostrophes are included. Words are case insensitive and are recorded in all lowercase, so "The" and "the" are both counted as "the".

#### Worker

Created by the Thread Manager. Repeatedly pulls the next available text file and scans it, keeping a private map of counts for the worker as a whole. A separate map is also created for each file, so that if an error occurs mid-scan, that file's map can be discarded. If a file scans successfully, its map is merged into the worker's collective map. If a file scan fails, the worker reports the file and the reason to the Thread Manager's error map, using a mutex and lock guard for safety.

#### Merger

Handles merging of maps within workers, and merges each worker's collective map into the main map. Used by workers. Edits the map owned by the Thread Manager under a mutex and lock guard for safety.

#### Reporter

Determines the top N words, breaking ties by taking the word that comes first alphabetically. Displays the results given the number of files, the count map, the error map, and the command line arguments. Deduces the number of successful scans from the number of files and the number of errors. Does not know about anything else.

## 4. Stretch Goals

- Recurse into subdirectories
