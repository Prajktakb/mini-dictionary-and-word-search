
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <limits>
using namespace std;

// ==========================================
// 1. HASH TABLE USING SEPARATE CHAINING
// ==========================================

struct Word
{
    string word;
    string meaning;
    Word* next;

    Word(string w, string m)
    {
        word = w;
        meaning = m;
        next = nullptr;
    }
};

class HashTable
{
private:
    static const int SIZE = 101;
    Word* table[SIZE];
    int count;

    int hashFunction(string key)
    {
        int hash = 0;

        for (char ch : key)
        {
            hash = (hash * 31 + ch) % SIZE;
        }

        return hash;
    }

public:
    HashTable()
    {
        count = 0;

        for (int i = 0; i < SIZE; i++)
        {
            table[i] = nullptr;
        }
    }

    Word* search(string key)
    {
        int index = hashFunction(key);
        Word* temp = table[index];

        while (temp != nullptr)
        {
            if (temp->word == key)
                return temp;

            temp = temp->next;
        }

        return nullptr;
    }

    bool insert(string word, string meaning)
    {
        if (search(word) != nullptr)
            return false;

        int index = hashFunction(word);

        Word* newNode = new Word(word, meaning);

        newNode->next = table[index];
        table[index] = newNode;

        count++;
        return true;
    }

    bool update(string word, string meaning)
    {
        Word* result = search(word);

        if (result == nullptr)
            return false;

        result->meaning = meaning;
        return true;
    }

    bool remove(string word)
    {
        int index = hashFunction(word);

        Word* current = table[index];
        Word* previous = nullptr;

        while (current != nullptr)
        {
            if (current->word == word)
            {
                if (previous == nullptr)
                    table[index] = current->next;
                else
                    previous->next = current->next;

                delete current;
                count--;

                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    int getCount()
    {
        return count;
    }

    void getAllWords(vector<string>& words)
    {
        for (int i = 0; i < SIZE; i++)
        {
            Word* temp = table[i];

            while (temp != nullptr)
            {
                words.push_back(temp->word);
                temp = temp->next;
            }
        }
    }

    ~HashTable()
    {
        for (int i = 0; i < SIZE; i++)
        {
            Word* temp = table[i];

            while (temp != nullptr)
            {
                Word* nextNode = temp->next;
                delete temp;
                temp = nextNode;
            }
        }
    }
};

// ==========================================
// 2. BINARY SEARCH TREE
// ==========================================

struct BSTNode
{
    string word;
    BSTNode* left;
    BSTNode* right;

    BSTNode(string w)
    {
        word = w;
        left = right = nullptr;
    }
};

class BST
{
private:
    BSTNode* root;

    BSTNode* insertNode(BSTNode* node, string word)
    {
        if (node == nullptr)
            return new BSTNode(word);

        if (word < node->word)
            node->left = insertNode(node->left, word);

        else if (word > node->word)
            node->right = insertNode(node->right, word);

        return node;
    }

    BSTNode* findMin(BSTNode* node)
    {
        while (node->left != nullptr)
            node = node->left;

        return node;
    }

    BSTNode* deleteNode(BSTNode* node, string word)
    {
        if (node == nullptr)
            return nullptr;

        if (word < node->word)
        {
            node->left = deleteNode(node->left, word);
        }
        else if (word > node->word)
        {
            node->right = deleteNode(node->right, word);
        }
        else
        {
            if (node->left == nullptr)
            {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr)
            {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }

            BSTNode* temp = findMin(node->right);

            node->word = temp->word;

            node->right = deleteNode(
                node->right, temp->word);
        }

        return node;
    }

    void inorder(BSTNode* node, HashTable& hash)
    {
        if (node == nullptr)
            return;

        inorder(node->left, hash);

        Word* result = hash.search(node->word);

        if (result != nullptr)
        {
            cout << result->word
                 << " : " << result->meaning << endl;
        }

        inorder(node->right, hash);
    }

public:
    BST()
    {
        root = nullptr;
    }

    void insert(string word)
    {
        root = insertNode(root, word);
    }

    void remove(string word)
    {
        root = deleteNode(root, word);
    }

    void display(HashTable& hash)
    {
        if (root == nullptr)
        {
            cout << "Dictionary is empty.\n";
            return;
        }

        cout << "\n--- Dictionary ---\n";
        inorder(root, hash);
    }
};

// ==========================================
// 3. RECENT SEARCH HISTORY
//    USING SINGLY LINKED LIST
// ==========================================

struct RecentNode
{
    string word;
    RecentNode* next;

    RecentNode(string w)
    {
        word = w;
        next = nullptr;
    }
};

class RecentSearch
{
private:
    RecentNode* head;

public:
    RecentSearch()
    {
        head = nullptr;
    }

    void add(string word)
    {
        // Avoid duplicate entries in recent history
        RecentNode* temp = head;
        RecentNode* previous = nullptr;

        while (temp != nullptr)
        {
            if (temp->word == word)
            {
                if (previous == nullptr)
                    head = temp->next;
                else
                    previous->next = temp->next;

                delete temp;
                break;
            }

            previous = temp;
            temp = temp->next;
        }

        RecentNode* newNode = new RecentNode(word);
        newNode->next = head;
        head = newNode;
    }

    void display()
    {
        if (head == nullptr)
        {
            cout << "No recent searches.\n";
            return;
        }

        cout << "\nRecent Searches:\n";

        RecentNode* temp = head;

        while (temp != nullptr)
        {
            cout << temp->word << endl;
            temp = temp->next;
        }
    }

    ~RecentSearch()
    {
        while (head != nullptr)
        {
            RecentNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// ==========================================
// 4. SIMILAR WORD SUGGESTIONS
//    USING EDIT DISTANCE
// ==========================================

int editDistance(string a, string b)
{
    int m = a.length();
    int n = b.length();

    vector<vector<int>> dp(
        m + 1, vector<int>(n + 1));

    for (int i = 0; i <= m; i++)
        dp[i][0] = i;

    for (int j = 0; j <= n; j++)
        dp[0][j] = j;

    for (int i = 1; i <= m; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if (a[i - 1] == b[j - 1])
            {
                dp[i][j] = dp[i - 1][j - 1];
            }
            else
            {
                dp[i][j] = 1 + min({
                    dp[i - 1][j],
                    dp[i][j - 1],
                    dp[i - 1][j - 1]
                });
            }
        }
    }

    return dp[m][n];
}

void suggestWords(string input, HashTable& hash)
{
    vector<string> words;
    hash.getAllWords(words);

    vector<pair<int, string>> suggestions;

    for (string word : words)
    {
        int distance = editDistance(input, word);

        if (distance <= 2 && word != input)
        {
            suggestions.push_back(
                {distance, word});
        }
    }

    sort(suggestions.begin(), suggestions.end());

    if (suggestions.empty())
    {
        cout << "No similar words found.\n";
        return;
    }

    cout << "\nDid you mean:\n";

    int limit = min(5, (int)suggestions.size());

    for (int i = 0; i < limit; i++)
    {
        cout << suggestions[i].second << endl;
    }
}

// ==========================================
// 5. MAIN DICTIONARY APPLICATION
// ==========================================

string normalize(string word)
{
    for (char& ch : word)
    {
        ch = tolower((unsigned char)ch);
    }

    return word;
}

int main()
{
    HashTable dictionary;
    BST tree;
    RecentSearch recent;

    int choice;
    string word, meaning;

    // Sample dictionary data
    dictionary.insert("algorithm",
                      "A step-by-step procedure to solve a problem.");

    dictionary.insert("array",
                      "A collection of elements stored in sequence.");

    dictionary.insert("stack",
                      "A linear data structure following LIFO.");

    dictionary.insert("queue",
                      "A linear data structure following FIFO.");

    dictionary.insert("tree",
                      "A hierarchical non-linear data structure.");

    dictionary.insert("graph",
                      "A collection of vertices and edges.");

    dictionary.insert("recursion",
                      "A function calling itself.");

    dictionary.insert("hashing",
                      "A technique used for fast data retrieval.");

    dictionary.insert("pointer",
                      "A variable that stores a memory address.");

    dictionary.insert("linkedlist",
                      "A collection of nodes connected by links.");

    vector<string> initialWords;
    dictionary.getAllWords(initialWords);

    for (string w : initialWords)
        tree.insert(w);

    do
    {
        cout << "\n========== MINI DICTIONARY ==========\n";
        cout << "1. Search Word\n";
        cout << "2. Add Word\n";
        cout << "3. Update Meaning\n";
        cout << "4. Delete Word\n";
        cout << "5. Display Dictionary\n";
        cout << "6. Similar Word Suggestions\n";
        cout << "7. Recent Searches\n";
        cout << "8. Total Word Count\n";
        cout << "9. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
            case 1:
            {
                cout << "Enter word to search: ";
                getline(cin, word);

                word = normalize(word);

                Word* result = dictionary.search(word);

                if (result != nullptr)
                {
                    cout << "\nWord: "
                         << result->word << endl;

                    cout << "Meaning: "
                         << result->meaning << endl;

                    recent.add(word);
                }
                else
                {
                    cout << "Word not found.\n";
                    suggestWords(word, dictionary);
                }

                break;
            }

            case 2:
            {
                cout << "Enter new word: ";
                getline(cin, word);

                word = normalize(word);

                cout << "Enter meaning: ";
                getline(cin, meaning);

                if (dictionary.insert(word, meaning))
                {
                    tree.insert(word);
                    cout << "Word added successfully.\n";
                }
                else
                {
                    cout << "Word already exists.\n";
                }

                break;
            }

            case 3:
            {
                cout << "Enter word to update: ";
                getline(cin, word);

                word = normalize(word);

                cout << "Enter new meaning: ";
                getline(cin, meaning);

                if (dictionary.update(word, meaning))
                {
                    cout << "Meaning updated successfully.\n";
                }
                else
                {
                    cout << "Word not found.\n";
                }

                break;
            }

            case 4:
            {
                cout << "Enter word to delete: ";
                getline(cin, word);

                word = normalize(word);

                if (dictionary.remove(word))
                {
                    tree.remove(word);
                    cout << "Word deleted successfully.\n";
                }
                else
                {
                    cout << "Word not found.\n";
                }

                break;
            }

            case 5:
            {
                tree.display(dictionary);
                break;
            }

            case 6:
            {
                cout << "Enter word for suggestions: ";
                getline(cin, word);

                word = normalize(word);

                suggestWords(word, dictionary);
                break;
            }

            case 7:
            {
                recent.display();
                break;
            }

            case 8:
            {
                cout << "Total words: "
                     << dictionary.getCount() << endl;
                break;
            }

            case 9:
            {
                cout << "Exiting Dictionary System.\n";
                break;
            }

            default:
            {
                cout << "Invalid choice. Try again.\n";
            }
        }

    } while (choice != 9);

    return 0;
}
