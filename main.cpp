#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <system_error>
#include <utility>

using namespace std;
namespace fs = std::filesystem;

// ============================================================
// 1. HASH TABLE: Exact word search using separate chaining
//    The table grows automatically when its load factor is high.
// ============================================================

struct Word {
    string word;
    string meaning;
    Word* next;

    Word(const string& w, const string& m)
        : word(w), meaning(m), next(nullptr) {}
};

class HashTable {
private:
    vector<Word*> buckets;
    size_t count;
    static constexpr double MAX_LOAD_FACTOR = 0.75;

    size_t hashFunction(const string& key, size_t capacity) const {
        unsigned long long hash = 0;
        for (unsigned char ch : key) {
            hash = (hash * 31ULL + ch) % capacity;
        }
        return static_cast<size_t>(hash);
    }

    void rehash() {
        const size_t newCapacity = buckets.size() * 2 + 1;
        vector<Word*> newBuckets(newCapacity, nullptr);

        for (Word*& head : buckets) {
            Word* current = head;
            while (current != nullptr) {
                Word* nextNode = current->next;
                const size_t newIndex = hashFunction(current->word, newCapacity);
                current->next = newBuckets[newIndex];
                newBuckets[newIndex] = current;
                current = nextNode;
            }
            head = nullptr;
        }

        buckets.swap(newBuckets);
    }

public:
    explicit HashTable(size_t initialCapacity = 211)
        : buckets(initialCapacity == 0 ? 211 : initialCapacity, nullptr),
          count(0) {}

    // This class owns dynamically allocated nodes, so shallow copying is unsafe.
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;
    HashTable(HashTable&&) = delete;
    HashTable& operator=(HashTable&&) = delete;

    Word* search(const string& key) const {
        const size_t index = hashFunction(key, buckets.size());
        Word* current = buckets[index];

        while (current != nullptr) {
            if (current->word == key) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

    bool insert(const string& word, const string& meaning) {
        if (search(word) != nullptr) {
            return false;
        }

        const size_t index = hashFunction(word, buckets.size());
        Word* node = new Word(word, meaning);
        node->next = buckets[index];
        buckets[index] = node;
        ++count;

        if (static_cast<double>(count) / buckets.size() > MAX_LOAD_FACTOR) {
            rehash();
        }
        return true;
    }

    bool update(const string& word, const string& meaning) {
        Word* found = search(word);
        if (found == nullptr) {
            return false;
        }
        found->meaning = meaning;
        return true;
    }

    bool remove(const string& word) {
        const size_t index = hashFunction(word, buckets.size());
        Word* current = buckets[index];
        Word* previous = nullptr;

        while (current != nullptr) {
            if (current->word == word) {
                if (previous != nullptr) {
                    previous->next = current->next;
                } else {
                    buckets[index] = current->next;
                }
                delete current;
                --count;
                return true;
            }
            previous = current;
            current = current->next;
        }
        return false;
    }

    size_t getCount() const {
        return count;
    }

    void getAllWords(vector<string>& words) const {
        for (Word* head : buckets) {
            for (Word* current = head; current != nullptr; current = current->next) {
                words.push_back(current->word);
            }
        }
    }

    void getAllRecords(vector<pair<string, string>>& records) const {
        for (Word* head : buckets) {
            for (Word* current = head; current != nullptr; current = current->next) {
                records.push_back({current->word, current->meaning});
            }
        }
    }

    ~HashTable() {
        for (Word*& head : buckets) {
            while (head != nullptr) {
                Word* nextNode = head->next;
                delete head;
                head = nextNode;
            }
        }
    }
};

// ============================================================
// 2. AVL TREE: Self-balancing Binary Search Tree for A-Z display
// ============================================================

struct BSTNode {
    string word;
    BSTNode* left;
    BSTNode* right;
    int height;

    explicit BSTNode(const string& w)
        : word(w), left(nullptr), right(nullptr), height(1) {}
};

class BST {
private:
    BSTNode* root;

    int nodeHeight(BSTNode* node) const {
        return node == nullptr ? 0 : node->height;
    }

    int balanceFactor(BSTNode* node) const {
        return node == nullptr ? 0 : nodeHeight(node->left) - nodeHeight(node->right);
    }

    void updateHeight(BSTNode* node) {
        if (node != nullptr) {
            node->height = 1 + max(nodeHeight(node->left), nodeHeight(node->right));
        }
    }

    BSTNode* rotateRight(BSTNode* y) {
        BSTNode* x = y->left;
        BSTNode* middle = x->right;

        x->right = y;
        y->left = middle;

        updateHeight(y);
        updateHeight(x);
        return x;
    }

    BSTNode* rotateLeft(BSTNode* x) {
        BSTNode* y = x->right;
        BSTNode* middle = y->left;

        y->left = x;
        x->right = middle;

        updateHeight(x);
        updateHeight(y);
        return y;
    }

    BSTNode* rebalance(BSTNode* node) {
        if (node == nullptr) {
            return nullptr;
        }

        updateHeight(node);
        const int balance = balanceFactor(node);

        // Left-heavy subtree.
        if (balance > 1) {
            if (balanceFactor(node->left) < 0) {
                node->left = rotateLeft(node->left);
            }
            return rotateRight(node);
        }

        // Right-heavy subtree.
        if (balance < -1) {
            if (balanceFactor(node->right) > 0) {
                node->right = rotateRight(node->right);
            }
            return rotateLeft(node);
        }

        return node;
    }

    BSTNode* insertNode(BSTNode* node, const string& word) {
        if (node == nullptr) {
            return new BSTNode(word);
        }

        if (word < node->word) {
            node->left = insertNode(node->left, word);
        } else if (word > node->word) {
            node->right = insertNode(node->right, word);
        } else {
            return node;
        }

        return rebalance(node);
    }

    BSTNode* minimum(BSTNode* node) const {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    BSTNode* deleteNode(BSTNode* node, const string& word) {
        if (node == nullptr) {
            return nullptr;
        }

        if (word < node->word) {
            node->left = deleteNode(node->left, word);
        } else if (word > node->word) {
            node->right = deleteNode(node->right, word);
        } else {
            if (node->left == nullptr || node->right == nullptr) {
                BSTNode* child = (node->left != nullptr) ? node->left : node->right;
                delete node;
                return child;
            }

            BSTNode* successor = minimum(node->right);
            node->word = successor->word;
            node->right = deleteNode(node->right, successor->word);
        }

        return rebalance(node);
    }

    void inorder(BSTNode* node, const HashTable& dictionary) const {
        if (node == nullptr) {
            return;
        }

        inorder(node->left, dictionary);
        Word* record = dictionary.search(node->word);
        if (record != nullptr) {
            cout << record->word << " : " << record->meaning << '\n';
        }
        inorder(node->right, dictionary);
    }

    void destroy(BSTNode* node) {
        if (node == nullptr) {
            return;
        }
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() : root(nullptr) {}

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;
    BST(BST&&) = delete;
    BST& operator=(BST&&) = delete;

    void insert(const string& word) {
        root = insertNode(root, word);
    }

    void remove(const string& word) {
        root = deleteNode(root, word);
    }

    void display(const HashTable& dictionary) const {
        if (root == nullptr) {
            cout << "Dictionary is empty.\n";
            return;
        }
        cout << "\n--- Dictionary (A to Z) ---\n";
        inorder(root, dictionary);
    }

    ~BST() {
        destroy(root);
    }
};

// ============================================================
// 3. RECENT SEARCHES: Singly linked list (maximum 10 entries)
// ============================================================

struct RecentNode {
    string word;
    RecentNode* next;

    explicit RecentNode(const string& w) : word(w), next(nullptr) {}
};

class RecentSearch {
private:
    RecentNode* head;
    static constexpr size_t MAX_RECENT = 10;

public:
    RecentSearch() : head(nullptr) {}

    RecentSearch(const RecentSearch&) = delete;
    RecentSearch& operator=(const RecentSearch&) = delete;
    RecentSearch(RecentSearch&&) = delete;
    RecentSearch& operator=(RecentSearch&&) = delete;

    void remove(const string& word) {
        RecentNode* current = head;
        RecentNode* previous = nullptr;

        while (current != nullptr) {
            if (current->word == word) {
                if (previous == nullptr) {
                    head = current->next;
                } else {
                    previous->next = current->next;
                }
                delete current;
                return;
            }
            previous = current;
            current = current->next;
        }
    }

    void add(const string& word) {
        // Move an already-present word to the front instead of duplicating it.
        remove(word);

        RecentNode* node = new RecentNode(word);
        node->next = head;
        head = node;

        // Keep only the ten most recent searches.
        RecentNode* current = head;
        for (size_t position = 1; current != nullptr && position < MAX_RECENT; ++position) {
            current = current->next;
        }

        if (current != nullptr && current->next != nullptr) {
            RecentNode* extra = current->next;
            current->next = nullptr;
            while (extra != nullptr) {
                RecentNode* nextNode = extra->next;
                delete extra;
                extra = nextNode;
            }
        }
    }

    void display() const {
        if (head == nullptr) {
            cout << "No recent searches.\n";
            return;
        }

        cout << "\nRecent searches (most recent first):\n";
        for (RecentNode* current = head; current != nullptr; current = current->next) {
            cout << current->word << '\n';
        }
    }

    ~RecentSearch() {
        while (head != nullptr) {
            RecentNode* nextNode = head->next;
            delete head;
            head = nextNode;
        }
    }
};

// ============================================================
// 4. EDIT DISTANCE: Efficient spelling suggestions
//    Uses two rows and a distance limit of 2.
// ============================================================

int editDistanceLimited(const string& first, const string& second, int limit) {
    if (limit < 0) {
        return limit + 1;
    }

    // A length difference greater than the limit cannot be a match.
    const size_t lengthDifference = first.size() > second.size()
        ? first.size() - second.size()
        : second.size() - first.size();
    if (lengthDifference > static_cast<size_t>(limit)) {
        return limit + 1;
    }

    const string* shorter = &first;
    const string* longer = &second;
    if (shorter->size() > longer->size()) {
        swap(shorter, longer);
    }

    const size_t m = shorter->size();
    const size_t n = longer->size();
    const int infinity = limit + 1;

    vector<int> previous(n + 1, infinity);
    vector<int> current(n + 1, infinity);

    for (size_t j = 0; j <= min(n, static_cast<size_t>(limit)); ++j) {
        previous[j] = static_cast<int>(j);
    }

    for (size_t i = 1; i <= m; ++i) {
        fill(current.begin(), current.end(), infinity);
        if (i <= static_cast<size_t>(limit)) {
            current[0] = static_cast<int>(i);
        }

        const size_t start = (i > static_cast<size_t>(limit))
            ? i - static_cast<size_t>(limit) : 1;
        const size_t end = min(n, i + static_cast<size_t>(limit));
        int rowMinimum = infinity;

        for (size_t j = start; j <= end; ++j) {
            const int cost = ((*shorter)[i - 1] == (*longer)[j - 1]) ? 0 : 1;
            current[j] = min({
                previous[j] + 1,
                current[j - 1] + 1,
                previous[j - 1] + cost
            });
            current[j] = min(current[j], infinity);
            rowMinimum = min(rowMinimum, current[j]);
        }

        if (rowMinimum > limit) {
            return infinity;
        }
        previous.swap(current);
    }

    return previous[n];
}

void suggestWords(const string& input, const HashTable& dictionary) {
    if (input.empty()) {
        cout << "Please enter a word for suggestions.\n";
        return;
    }

    vector<string> words;
    dictionary.getAllWords(words);

    vector<pair<int, string>> suggestions;
    const int MAX_DISTANCE = 2;

    for (const string& word : words) {
        if (word == input) {
            continue;
        }

        const int distance = editDistanceLimited(input, word, MAX_DISTANCE);
        if (distance <= MAX_DISTANCE) {
            suggestions.push_back({distance, word});
        }
    }

    sort(suggestions.begin(), suggestions.end());

    if (suggestions.empty()) {
        cout << "No similar words found.\n";
        return;
    }

    cout << "\nDid you mean?\n";
    for (size_t i = 0; i < suggestions.size() && i < 5; ++i) {
        cout << suggestions[i].second << '\n';
    }
}

// ============================================================
// 5. HELPER FUNCTIONS: Normalization and validation
// ============================================================

// Removes whitespace and converts letters to lowercase.
// Example: "Linked List" becomes "linkedlist".
string normalizeSearchWord(const string& input) {
    string result;
    result.reserve(input.size());

    for (unsigned char ch : input) {
        if (!isspace(ch)) {
            result += static_cast<char>(tolower(ch));
        }
    }
    return result;
}

bool validWord(const string& word) {
    if (word.empty()) {
        return false;
    }

    for (unsigned char ch : word) {
        if (ch < 'a' || ch > 'z') {
            return false;
        }
    }
    return true;
}

string trim(const string& input) {
    size_t first = 0;
    while (first < input.size() &&
           isspace(static_cast<unsigned char>(input[first]))) {
        ++first;
    }

    size_t last = input.size();
    while (last > first &&
           isspace(static_cast<unsigned char>(input[last - 1]))) {
        --last;
    }
    return input.substr(first, last - first);
}

bool validMeaning(const string& meaning) {
    return !trim(meaning).empty() && meaning.find('|') == string::npos;
}

bool readLine(const string& prompt, string& value) {
    cout << prompt;
    return static_cast<bool>(getline(cin, value));
}

// ============================================================
// 6. FILE HANDLING: Permanent dictionary storage
//    File format: word|meaning
//    Existing empty files remain empty; only missing files seed data.
// ============================================================

const string FILE_NAME = "dictionary.txt";

enum class LoadStatus {
    Loaded,
    Missing,
    Error
};

struct LoadReport {
    LoadStatus status;
    size_t loadedCount;
    size_t skippedCount;
};

LoadReport loadDictionary(HashTable& dictionary, BST& tree) {
    error_code filesystemError;
    const bool fileExists = fs::exists(FILE_NAME, filesystemError);

    if (filesystemError) {
        return {LoadStatus::Error, 0, 0};
    }
    if (!fileExists) {
        return {LoadStatus::Missing, 0, 0};
    }

    ifstream file(FILE_NAME);
    if (!file.is_open()) {
        return {LoadStatus::Error, 0, 0};
    }

    size_t skipped = 0;
    string line;
    vector<pair<string, string>> validRecords;

    // Read and validate the complete file before changing the data structures.
    // If a read error occurs, no partial data will be treated as a successful load.
    while (getline(file, line)) {
        if (line.empty()) {
            ++skipped;
            continue;
        }

        const size_t separator = line.find('|');
        if (separator == string::npos ||
            line.find('|', separator + 1) != string::npos) {
            ++skipped;
            continue;
        }

        // Normalize old/manual file entries just like user-entered words.
        const string word = normalizeSearchWord(line.substr(0, separator));
        const string meaning = trim(line.substr(separator + 1));

        if (!validWord(word) || !validMeaning(meaning)) {
            ++skipped;
            continue;
        }

        validRecords.push_back({word, meaning});
    }

    if (file.bad()) {
        return {LoadStatus::Error, 0, skipped};
    }

    size_t loaded = 0;
    for (const auto& record : validRecords) {
        if (dictionary.insert(record.first, record.second)) {
            tree.insert(record.first);
            ++loaded;
        } else {
            ++skipped; // Duplicate entry after normalization.
        }
    }

    return {LoadStatus::Loaded, loaded, skipped};
}

bool saveDictionary(const HashTable& dictionary) {
    const fs::path target(FILE_NAME);
    const fs::path temporary(FILE_NAME + ".tmp");
    const fs::path backup(FILE_NAME + ".bak");

    vector<pair<string, string>> records;
    dictionary.getAllRecords(records);
    sort(records.begin(), records.end());

    // Write to a temporary file first, so a failed write does not truncate
    // the last successfully saved dictionary.
    ofstream file(temporary, ios::out | ios::trunc);
    if (!file.is_open()) {
        return false;
    }

    for (const auto& record : records) {
        file << record.first << '|' << record.second << '\n';
        if (!file) {
            file.close();
            error_code ignored;
            fs::remove(temporary, ignored);
            return false;
        }
    }

    file.flush();
    if (!file) {
        file.close();
        error_code ignored;
        fs::remove(temporary, ignored);
        return false;
    }

    file.close();
    if (!file) {
        error_code ignored;
        fs::remove(temporary, ignored);
        return false;
    }

    error_code ec;
    const bool targetExists = fs::exists(target, ec);
    if (ec) {
        fs::remove(temporary, ec);
        return false;
    }

    // Clear an old backup before moving the current file.
    if (fs::exists(backup, ec)) {
        if (ec) {
            fs::remove(temporary, ec);
            return false;
        }
        fs::remove(backup, ec);
        if (ec) {
            fs::remove(temporary, ec);
            return false;
        }
    } else if (ec) {
        fs::remove(temporary, ec);
        return false;
    }

    bool originalMoved = false;
    if (targetExists) {
        fs::rename(target, backup, ec);
        if (ec) {
            error_code ignored;
            fs::remove(temporary, ignored);
            return false;
        }
        originalMoved = true;
    }

    fs::rename(temporary, target, ec);
    if (ec) {
        // Restore the old file if replacing it failed.
        if (originalMoved) {
            error_code restoreError;
            fs::rename(backup, target, restoreError);
        }
        error_code ignored;
        fs::remove(temporary, ignored);
        return false;
    }

    if (originalMoved) {
        error_code ignored;
        fs::remove(backup, ignored);
    }

    return true;
}

// ============================================================
// 7. PREDEFINED WORDS
// ============================================================

void addSampleWords(HashTable& dictionary, BST& tree) {
    const pair<string, string> samples[] = {
        {"algorithm", "A step-by-step procedure for solving a problem."},
        {"algebra", "A branch of mathematics using symbols and equations."},
        {"almanac", "A yearly publication containing useful information."},
        {"array", "A collection of elements stored in indexed positions."},
        {"binary", "A number system using only 0 and 1."},
        {"browser", "Software used to access websites."},
        {"class", "A blueprint for creating objects in C++."},
        {"computer", "An electronic device that processes data."},
        {"compile", "To translate source code into executable form."},
        {"compiler", "A program that translates source code."},
        {"data", "Facts or information that can be processed."},
        {"database", "An organized collection of information."},
        {"debug", "To find and correct errors in a program."},
        {"dictionary", "A collection of words and their meanings."},
        {"dynamic", "Able to change or grow during execution."},
        {"function", "A reusable block of program statements."},
        {"graph", "A structure consisting of vertices and edges."},
        {"hashing", "A method that maps keys to table positions."},
        {"index", "A position used to access an element."},
        {"linkedlist", "Nodes connected together using pointers."},
        {"memory", "The computer area used to store data."},
        {"pointer", "A variable that stores a memory address."},
        {"program", "Instructions written to perform a task."},
        {"queue", "A linear structure following FIFO order."},
        {"recursion", "A technique where a function calls itself."},
        {"search", "The process of finding a particular item."},
        {"sorting", "Arranging data in a specified order."},
        {"stack", "A linear structure following LIFO order."},
        {"tree", "A hierarchical non-linear data structure."},
        {"vector", "A dynamic array provided by the C++ STL."},
        {"vocabulary", "The set of words known or used by a person."},
        {"word", "A unit of language with meaning."}
    };

    for (const auto& item : samples) {
        if (dictionary.insert(item.first, item.second)) {
            tree.insert(item.first);
        }
    }
}

// ============================================================
// 8. MAIN FUNCTION
// ============================================================

int main() {
    HashTable dictionary;
    BST tree;
    RecentSearch recent;

    const LoadReport report = loadDictionary(dictionary, tree);
    const bool savingAllowed = (report.status != LoadStatus::Error);
    const auto trySave = [&]() {
        return savingAllowed && saveDictionary(dictionary);
    };

    if (report.status == LoadStatus::Missing) {
        addSampleWords(dictionary, tree);
        if (trySave()) {
            cout << "Sample dictionary created and saved to " << FILE_NAME << ".\n";
        } else {
            cout << "Warning: Sample words are loaded, but the file could not be saved.\n";
        }
    } else if (report.status == LoadStatus::Error) {
        cout << "Warning: Could not read the dictionary file correctly.\n";
        cout << "No partial records were loaded.\n";
        cout << "Saving is disabled to protect the existing file from being overwritten.\n";
    } else {
        cout << "Dictionary loaded from " << FILE_NAME << ".\n";
        cout << "Valid words loaded: " << report.loadedCount << '\n';
        if (report.skippedCount > 0) {
            cout << "Invalid or duplicate records skipped: " << report.skippedCount << '\n';
        }
        if (report.loadedCount == 0) {
            cout << "The file contains no valid words; the dictionary will remain empty.\n";
        }
    }

    bool running = true;

    while (running) {
        cout << "\n========== MINI DICTIONARY =========="
             << "\n1. Search Word"
             << "\n2. Add Word"
             << "\n3. Update Meaning"
             << "\n4. Delete Word"
             << "\n5. Display Dictionary (A-Z)"
             << "\n6. Similar Word Suggestions"
             << "\n7. Recent Searches"
             << "\n8. Total Word Count"
             << "\n9. Save Dictionary"
             << "\n10. Exit"
             << "\nEnter your choice: ";

        string choiceLine;
        if (!getline(cin, choiceLine)) {
            cout << "\nInput ended. Saving dictionary before exit.\n";
            break;
        }

        istringstream input(choiceLine);
        int choice = 0;
        char extraCharacter;
        if (!(input >> choice) || (input >> extraCharacter)) {
            cout << "Please enter one valid menu number from 1 to 10.\n";
            continue;
        }

        string word;
        string meaning;

        switch (choice) {
        case 1: { // SEARCH WORD
            if (!readLine("Enter word to search: ", word)) {
                running = false;
                break;
            }

            word = normalizeSearchWord(word);
            if (word.empty()) {
                cout << "Please enter a word.\n";
                break;
            }

            Word* result = dictionary.search(word);
            if (result != nullptr) {
                cout << "\nWord: " << result->word
                     << "\nMeaning: " << result->meaning << '\n';
                recent.add(word);
            } else {
                cout << "Word not found.\n";
                suggestWords(word, dictionary);
            }
            break;
        }

        case 2: { // ADD WORD
            if (!readLine("Enter new word (letters a-z; spaces are allowed): ", word)) {
                running = false;
                break;
            }

            word = normalizeSearchWord(word);
            if (!validWord(word)) {
                cout << "Invalid word. Use letters a-z only.\n";
                break;
            }

            if (!readLine("Enter meaning: ", meaning)) {
                running = false;
                break;
            }
            meaning = trim(meaning);
            if (!validMeaning(meaning)) {
                cout << "Meaning cannot be empty or contain the | character.\n";
                break;
            }

            if (dictionary.insert(word, meaning)) {
                tree.insert(word);
                if (trySave()) {
                    cout << "Word added and saved successfully.\n";
                } else if (!savingAllowed) {
                    cout << "Word added in memory only; saving is disabled because the existing file could not be read safely.\n";
                } else {
                    cout << "Word added in memory, but saving to file failed.\n";
                }
            } else {
                cout << "Word already exists.\n";
            }
            break;
        }

        case 3: { // UPDATE MEANING
            if (!readLine("Enter word to update: ", word)) {
                running = false;
                break;
            }

            word = normalizeSearchWord(word);
            if (!validWord(word) || dictionary.search(word) == nullptr) {
                cout << "Word not found.\n";
                break;
            }

            if (!readLine("Enter new meaning: ", meaning)) {
                running = false;
                break;
            }
            meaning = trim(meaning);
            if (!validMeaning(meaning)) {
                cout << "Meaning cannot be empty or contain the | character.\n";
                break;
            }

            dictionary.update(word, meaning);
            if (trySave()) {
                cout << "Meaning updated and saved.\n";
            } else if (!savingAllowed) {
                cout << "Meaning updated in memory only; saving is disabled because the existing file could not be read safely.\n";
            } else {
                cout << "Meaning updated in memory, but saving to file failed.\n";
            }
            break;
        }

        case 4: { // DELETE WORD
            if (!readLine("Enter word to delete: ", word)) {
                running = false;
                break;
            }

            word = normalizeSearchWord(word);
            if (dictionary.remove(word)) {
                tree.remove(word);
                recent.remove(word);
                if (trySave()) {
                    cout << "Word deleted and changes saved.\n";
                } else if (!savingAllowed) {
                    cout << "Word deleted in memory only; saving is disabled because the existing file could not be read safely.\n";
                } else {
                    cout << "Word deleted in memory, but saving to file failed.\n";
                }
            } else {
                cout << "Word not found.\n";
            }
            break;
        }

        case 5: // DISPLAY A-Z
            tree.display(dictionary);
            break;

        case 6: { // SIMILAR WORD SUGGESTIONS
            if (!readLine("Enter word for spelling suggestions: ", word)) {
                running = false;
                break;
            }
            word = normalizeSearchWord(word);
            suggestWords(word, dictionary);
            break;
        }

        case 7: // RECENT SEARCHES
            recent.display();
            break;

        case 8: // TOTAL WORD COUNT
            cout << "Total words: " << dictionary.getCount() << '\n';
            break;

        case 9: // MANUAL SAVE
            if (trySave()) {
                cout << "Dictionary saved to " << FILE_NAME << ".\n";
            } else if (!savingAllowed) {
                cout << "Saving is disabled because the existing dictionary file could not be read safely.\n";
            } else {
                cout << "Warning: Could not save dictionary.\n";
            }
            break;

        case 10: // EXIT
            running = false;
            break;

        default:
            cout << "Invalid choice. Select a number from 1 to 10.\n";
        }
    }

    if (!savingAllowed) {
        cout << "Dictionary was not saved because the existing file could not be read safely.\n";
    } else if (trySave()) {
        cout << "Dictionary saved. Exiting program.\n";
    } else {
        cout << "Warning: Could not save the dictionary before exit.\n";
    }

    return 0;
}
