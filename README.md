# 📚 Mini Dictionary – Data Structures Project

A menu-driven **Mini Dictionary application developed in C++** as part of the Data Structures (DS) subject. This project demonstrates the practical implementation of multiple data structures and algorithms to perform dictionary operations efficiently.

## 📌 Project Overview

The Mini Dictionary allows users to search, add, update, and delete words along with their meanings. It also provides alphabetical word display, spelling suggestions, recent search history, and permanent storage using file handling.

The project combines different data structures to improve searching, sorting, memory management, and overall functionality.

## 🎯 Objectives

- To implement different data structures in a real-world application.
- To provide efficient word searching and dictionary management.
- To understand hashing and collision handling.
- To implement a self-balancing Binary Search Tree.
- To use linked lists for managing recent searches.
- To apply Dynamic Programming for spelling suggestions.
- To store dictionary data permanently using file handling.

## ✨ Features

- 🔍 Search for a word and display its meaning.
- ➕ Add new words to the dictionary.
- ✏️ Update the meaning of existing words.
- ❌ Delete words from the dictionary.
- 📖 Display all words in alphabetical order.
- 💡 Suggest similar words for misspelled searches.
- 🕒 Maintain recent search history.
- 🔢 Display the total number of dictionary words.
- 💾 Save dictionary data permanently.
- 🔄 Load saved dictionary data automatically.
- 🛡️ Input validation and duplicate word prevention.

## 🧠 Data Structures Used

### 1. Hash Table

**Purpose:** Efficient searching, insertion, and deletion of dictionary words.

- Uses a hash function to calculate the index of a word.
- Handles collisions using separate chaining.
- Supports dynamic resizing when the table becomes crowded.

**Why used?**  
A hash table provides fast average-case searching, making it suitable for retrieving word meanings.

### 2. AVL Tree

**Purpose:** Display dictionary words in alphabetical order.

- A self-balancing Binary Search Tree.
- Maintains balance using rotations.
- Uses in-order traversal to display words alphabetically.

**Why used?**  
An AVL tree maintains balanced height and provides efficient searching, insertion, and deletion while supporting sorted traversal.

### 3. Singly Linked List

**Purpose:** Store recent searches.

- Stores recently searched words.
- Adds the latest search at the beginning.
- Maintains a maximum of 10 recent searches.

**Why used?**  
A linked list allows efficient insertion and deletion of nodes without shifting elements.

### 4. Dynamic Programming

**Purpose:** Generate spelling suggestions.

- Uses the Levenshtein Edit Distance algorithm.
- Calculates the minimum character changes required to convert one word into another.
- Suggests similar words when the searched word is not found.

**Why used?**  
Dynamic Programming avoids repeatedly calculating the same subproblems and helps identify possible spelling corrections.

## ⚙️ Technologies Used

- **Programming Language:** C++
- **Compiler Standard:** C++17
- **Concepts:** Data Structures and Algorithms
- **File Handling:** C++ File I/O
- **Development Environment:** Visual Studio Code / Command Prompt

## 📂 Project Structure

```text
Mini-Dictionary/
│
├── mini_dictionary_fixed.cpp
├── dictionary.txt
└── README.md
```

- `mini_dictionary_fixed.cpp` – Main C++ source code.
- `dictionary.txt` – Stores dictionary words and meanings. Created automatically by the program when required.
- `README.md` – Project documentation.

## 🚀 How to Run the Project

### Prerequisites

- Install a C++ compiler supporting C++17, such as GCC or MinGW-w64.
- Install Visual Studio Code (optional).

### Step 1: Clone the Repository

```bash
git clone https://github.com/your-username/mini-dictionary.git
```

### Step 2: Open the Project Folder

```bash
cd mini-dictionary
```

### Step 3: Compile the Program

```bash
g++ -std=c++17 -Wall -Wextra -pedantic mini_dictionary_fixed.cpp -o dictionary.exe
```

### Step 4: Run the Program

On Windows:

```bash
.\dictionary.exe
```

On Linux or macOS:

```bash
./dictionary
```

## 📋 Menu Options

| Option | Operation |
|---|---|
| 1 | Search Word |
| 2 | Add Word |
| 3 | Update Meaning |
| 4 | Delete Word |
| 5 | Display Dictionary (A–Z) |
| 6 | Similar Word Suggestions |
| 7 | Recent Searches |
| 8 | Total Word Count |
| 9 | Save Dictionary |
| 10 | Exit |

## 💾 File Handling

The program stores dictionary records in `dictionary.txt`.

Each record follows this format:

```text
word|meaning
```

The dictionary is loaded automatically when the program starts. Changes made through adding, updating, or deleting words are saved to the file.

This allows dictionary data to remain available even after the program is closed.

## ⏱️ Time Complexity

| Operation | Average / Typical Complexity |
|---|---|
| Hash Table Search | O(1) average |
| Hash Table Insertion | O(1) average |
| Hash Table Deletion | O(1) average |
| AVL Tree Search | O(log n) |
| AVL Tree Insertion | O(log n) |
| AVL Tree Deletion | O(log n) |
| Alphabetical Display | O(n) |
| Edit Distance | O(m × k) per compared word |

Where:

- `n` = Number of dictionary words
- `m` = Length of the searched word
- `k` = Length of a dictionary word

## 🔮 Future Scope

- Develop a graphical user interface (GUI).
- Add support for synonyms and antonyms.
- Include example sentences for dictionary words.
- Support multiple languages.
- Add voice-based word searching.
- Expand the dictionary with a larger vocabulary.
- Implement automated testing.

## 🎓 Learning Outcomes

Through this project, we learned:

- Practical implementation of Hash Tables.
- Collision handling using separate chaining.
- AVL Tree insertion, deletion, and rotations.
- Linked List operations.
- Dynamic Programming using Edit Distance.
- File handling in C++.
- Combining multiple data structures in one application.

## 👨‍💻 Project Details

- **Project Name:** Mini Dictionary
- **Subject:** Data Structures (DS)
- **Language:** C++
- **Project Type:** Academic / College Project

---

⭐ If you find this project useful, feel free to explore the code and learn how different data structures work together in a practical application.
