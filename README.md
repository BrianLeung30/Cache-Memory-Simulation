[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/u7UkUYQj)
#### CPTS 360 Programming Assignment 1

Base code and documentation for WSU CPTS360 Programming Assignment 1 (Cache Scheduler)

**Files:**

`Makefile`	      _Compiles your simulator_

`cachesim.c`		        _Simulator main source file_

`traces/`		        _Directory containing sample inputs and sample outputs_

## AI Usage

#### ChatGPT prompt: (I inputted my original documentation and asked ChatGPT to make it more clear)

Name: Brian Leung
ID: 11850802
Document Overview: We will first discuss the components of the program in the components section. Then we will discuss how the whole program works.
Key Components:
Cache_Line struct: This is a struct that is supposed to represent a cache line. It contains a tag (c string), valid (bool represented as int), and least recently used counter (int). It does not actually store any actual memory, since this simulation doesn’t require that.
Cache array: This is supposed to represent the whole cache. This is a 2D array of Cache_Line, (cache sets × lines per set). It was represented as a 1D array since it was simpler to dynamically molloc memory for a 1D array, then manually index it.
Use_Cache function: This function is supposed to represent accessing memory. This function would be called once to represent store or load, and twice to represent modify (since modify is a load followed by a store). This function is given the set index and tag as arguments (other arguments are given as well, but not important for summary). Then it goes into the Cache array, looks through the corresponding set, and checks if there is a matching tag. If a matching tag is found, it is a hit, and we exit the function. If a matching tag was not found, it is a miss. Then, we look through the cache set again to see if there is a empty cache line (valid == 0). If there is an empty cache line, we just insert into the empty line. Otherwise, we find the least recently used cache_line (by comparing the least recently used counter of each cache_line) and evict a line.
Run_Cache_simulator function: This function opens the filestream, initializes some variables, etc, then calls Execute_cache_simulator function, which contains the core logic.
Execute_cache_simulator function: This function reads the input from the file line by line. It parses each input and finds the operation and address (ignores size, as suggested in PA instructions). It then converts the hex address into binary, then parses the binary address into tag and set index (throwing away offset bits, since it is irrelevant for this simulator). The set index is converted into a decimal representation, leaving us now with a binary tag, and a decimal set index. Then we call the Use_Cache function once or twice depending on the operation we need to perform, with input parameters tag, set index, and others.
Verbose flag: Verbose flag was implemented as printf statements within Execute_cache_simulator and Use_Cache function that will only execute if verbose flag is on.
Program Overview:
The program gets command line arguments using getopt as suggested in the PA instructions. The arguments are passed to run_cache_simulator, which opens the file and calls execute_cache_simulator. In execute_cache_simulator, the 2D cache array is initialized. Then the file is read line by line, and Use_Cache is called correspondingly. The program keeps track of hits, misses, and evictions, which is outputted to print_summary function.


make this more clear

#### ChatGPT output: 

Here’s a clearer, more structured version of your document:

Name: Brian Leung
ID: 11850802

Document Overview

This document explains the cache simulator program in two parts:

Components – descriptions of the key structures and functions.

Program Flow – how these components work together to simulate the cache.

Key Components
1. Cache_Line struct

Represents a single cache line.

Fields:

tag: a C string identifying the memory block.

valid: an integer used as a boolean (0 = invalid, 1 = valid).

lru_counter: an integer tracking least-recently-used (LRU) status.

Note: This struct does not store actual memory data, since the simulator only tracks hits, misses, and evictions.

2. Cache array

Represents the entire cache.

Structured as a 2D array of Cache_Line objects: (number of sets × lines per set).

Implemented as a 1D array for simpler dynamic memory allocation, with manual indexing used to map to sets and lines.

3. Use_Cache function

Simulates accessing memory (load, store, or modify).

Input: set index, tag, and other parameters.

Process:

Search the given set for a matching tag.

If found → hit (return immediately).

If not found → miss. Then:

Check for an empty line (valid == 0). If one exists, insert the new line.

If no empty line exists, select the line with the highest LRU counter → evict and replace.

4. Run_Cache_Simulator function

Handles program setup.

Tasks:

Open input file stream.

Initialize variables.

Call Execute_Cache_Simulator to run the main simulation logic.

5. Execute_Cache_Simulator function

Reads input trace file line by line.

For each line:

Parse the operation type (load, store, modify) and memory address. (The size field is ignored as per PA instructions.)

Convert the hex address to binary.

Split the binary into tag and set index (discard offset bits).

Tag = binary string.

Set index = decimal integer.

Call Use_Cache one or two times depending on the operation:

Load → once.

Store → once.

Modify → twice (load + store).

6. Verbose flag

Optional command-line flag.

When enabled, extra debug output (printf statements) is displayed in Execute_Cache_Simulator and Use_Cache.

Helps trace each cache access step-by-step.

Program Overview

Command-line arguments are parsed with getopt (per PA instructions).

Arguments are passed to Run_Cache_Simulator.

Inside Run_Cache_Simulator:

Input file is opened.

Execute_Cache_Simulator is called.

Inside Execute_Cache_Simulator:

Cache array is initialized.

File is read line by line.

Each memory access is simulated with Use_Cache.

Throughout execution, the program counts:

Hits

Misses

Evictions

At the end, results are printed via print_summary.

👉 Would you like me to make this even shorter into a 1-page summary (like a project report format), or do you prefer keeping the detailed breakdown with bullet points?

#### GitHub Copilot:
I used the code completion feature for this project. I never prompted the chat bot for code. 
