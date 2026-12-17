# C Inverted Search

## Overview

C Inverted Search is a file-based search application developed using the C programming language.

The project uses a Hash Table and Linked Lists to create an inverted index of words from multiple text files. It allows users to efficiently search for words and identify the files in which they appear.

## Features

- **File Validation:** Validates input files and prevents duplicate file entries.
- **Database Creation:** Reads multiple text files and builds an inverted index.
- **Word Indexing:** Stores each unique word along with its occurrence count and associated filenames.
- **Search:** Searches for a specific word and displays the files containing it.
- **Display:** Displays the complete inverted index.
- **Update:** Adds new files to the existing database.
- **Save:** Saves the database information into an output file.

## Data Structures Used

### 1. Hash Table
- Uses 27 buckets for indexing words.
- Alphabetical words are mapped to indexes 0–25.
- Other starting characters are mapped to index 26.

### 2. Main Node
Stores:
- Unique word
- Number of files containing the word
- Pointer to the corresponding subnode list
- Pointer to the next main node

### 3. Sub Node
Stores:
- Filename
- Number of occurrences of the word in that file
- Pointer to the next subnode

### 4. Singly Linked List
Used to maintain the list of input filenames.

## Technologies Used

- Programming Language: C
- Data Structures: Hash Table, Singly Linked Lists
- Concepts: Dynamic Memory Allocation, File Handling, String Manipulation, Pointers

## How It Works

1. Accepts multiple text files as command-line arguments.
2. Validates the input files.
3. Reads the contents of each file.
4. Extracts words and maps them to hash table indexes.
5. Creates an inverted index using main nodes and subnodes.
6. Allows users to search, display, update and save the database.

## Compilation

Compile the source files using GCC:

```bash
gcc src/*.c -I include -o inverted_search
```

## Execution

Pass the text files as command-line arguments:

```bash
./inverted_search sample_files/file1.txt sample_files/file2.txt
```

On Windows:

```bash
inverted_search.exe sample_files/file1.txt sample_files/file2.txt
```

## Menu Operations

The application provides the following operations:

1. Display Database
2. Update Database
3. Search Word
4. Save Database
5. Exit

## Learning Outcomes

- Practical implementation of Hash Tables and Linked Lists.
- Understanding dynamic memory allocation.
- File handling and text processing in C.
- Working with pointers and structures.
- Implementing searching and indexing operations.

## Author

Adithyan S

B.Tech – Electronics and Communication Engineering
