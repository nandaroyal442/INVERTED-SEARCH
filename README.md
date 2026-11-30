# INVERTED-SEARCH

# Inverted Search Using C

## Project Description

Inverted Search is a file indexing project developed using the C programming language. It is used to search for words across multiple text files efficiently.

The project creates an inverted index using a Hash Table and Linked Lists. Each word is stored along with the filenames in which it appears and the number of occurrences in each file.

This helps retrieve information quickly without searching every file from the beginning each time.

## Features

- Create an inverted index from multiple text files.
- Search for a specific word.
- Display the number of files containing a word.
- Display the frequency of a word in each file.
- Update the database with additional files.
- Save and display the database.
- Supports efficient word searching using a Hash Table.

## Technologies Used

- Programming Language: C
- Data Structures: Hash Table
- Singly Linked Lists
- Pointers
- Dynamic Memory Allocation
- File Handling
- String Manipulation

## Data Structures Used

### 1. Hash Table
- Stores words based on their hash index.
- Helps locate words efficiently.

### 2. Main Node
- Stores the word.
- Stores the number of files containing the word.
- Points to the subnode list.

### 3. Sub Node
- Stores the filename.
- Stores the frequency of the word in that file.
- Points to the next subnode.

## Project Structure

```text
Inverted-Search/
│
├── main.c
├── create_database.c
├── search_database.c
├── display_database.c
├── update_database.c
├── save_database.c
├── inverted_search.h
└── Makefile
```

## Compilation

Compile the source files using GCC:

```bash
gcc *.c -o inverted_search
```

## Execution

Run the program by passing text files as command-line arguments:

```bash
./inverted_search file1.txt file2.txt file3.txt
```

## Sample Output

```text
Word 'hi' is present in 2 files

In file1.txt : 3 times
In file2.txt : 2 times
```

## Learning Outcomes

- Understanding of Hash Tables.
- Practical implementation of Linked Lists.
- Improved knowledge of file handling in C.
- Understanding dynamic memory allocation.
- Learned efficient searching and indexing techniques.
- Improved problem-solving and debugging skills.

## Applications

- Search engines
- File indexing systems
- Document management systems
- Text searching applications
- Information retrieval systems

## Author

**Nanda Royal**

GitHub: https://github.com/nandaroyal442
