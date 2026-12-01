 /************************************************************
 CMP2003 - Data Structures
 LAB 8 - Searching and Hashing

 Build & run:
 g++ -Wall --std=c++17 MainProgram.cpp -o main && ./main
************************************************************/

#include <iostream>
#include <string>
#include <stdexcept>

using namespace std;

// ==========================================================
// PART A - SEARCHING
// ==========================================================

// Q1 - Sequential search
int seqSearch(const int list[], int length,
              int item, int& comparisons)
{
    comparisons = 0;

    for (int i = 0; i < length; ++i)
    {
        ++comparisons;

        if (list[i] == item)
        {
            return i;
        }
    }

    return -1;
}

// Q2 - Binary search
int binarySearch(const int list[], int length,
                 int item, int& comparisons)
{
    comparisons = 0;

    int first = 0;
    int last = length - 1;

    while (first <= last)
    {
        int mid = first + (last - first) / 2;
        int value = list[mid];

        ++comparisons;

        if (value == item)
        {
            return mid;
        }

        if (value > item)
        {
            last = mid - 1;
        }
        else
        {
            first = mid + 1;
        }
    }

    return -1;
}

// Q3 - Interpolation search
int interpolationSearch(const int list[], int length,
                        int item, int& comparisons)
{
    comparisons = 0;

    int low = 0;
    int high = length - 1;

    while (low <= high &&
           item >= list[low] &&
           item <= list[high])
    {
        int pos;

        if (list[low] == list[high])
        {
            pos = low;
        }
        else
        {
            long long numerator =
                (static_cast<long long>(item) - list[low])
                * (high - low);

            long long denominator =
                static_cast<long long>(list[high]) - list[low];

            pos = low + static_cast<int>(
                numerator / denominator
            );
        }

        int value = list[pos];
        ++comparisons;

        if (value == item)
        {
            return pos;
        }

        if (value < item)
        {
            low = pos + 1;
        }
        else
        {
            high = pos - 1;
        }
    }

    return -1;
}

// ==========================================================
// PART B - HASHING
// Keys are nonnegative.
// ==========================================================

const int EMPTY = -1;

// ==========================================================
// LINEAR PROBING HASH TABLE
// ==========================================================

class hashTable {
public:
    hashTable(int size = 13);
    ~hashTable();

    hashTable(const hashTable&) = delete;
    hashTable& operator=(const hashTable&) = delete;

    int hashFunction(int key) const {
        return key % HTSize;
    }

    int size() const {
        return length;
    }

    bool isFull() const {
        return length == HTSize;
    }

    void print() const;

    void insert(int key);
    int search(int key) const;

protected:
    int HTSize;
    int length;
    int* table;
};

hashTable::hashTable(int size)
{
    HTSize = (size > 0) ? size : 13;
    length = 0;

    table = new int[HTSize];

    for (int i = 0; i < HTSize; ++i)
    {
        table[i] = EMPTY;
    }
}

hashTable::~hashTable()
{
    delete[] table;
}

void hashTable::print() const
{
    for (int i = 0; i < HTSize; ++i)
    {
        cout << "[" << i << "] ";

        if (table[i] == EMPTY)
        {
            cout << "-";
        }
        else
        {
            cout << table[i];
        }

        cout << "   ";
    }

    cout << endl;
}

// Q4 - Insert with linear probing
void hashTable::insert(int key)
{
    if (isFull())
    {
        cerr << "Hash table is full\n";
        return;
    }

    int index = hashFunction(key);

    while (table[index] != EMPTY)
    {
        if (table[index] == key)
        {
            cerr << "Duplicate key\n";
            return;
        }

        index = (index + 1) % HTSize;
    }

    table[index] = key;
    ++length;
}

// Q5 - Search with linear probing
int hashTable::search(int key) const
{
    int index = hashFunction(key);

    for (int probes = 0; probes < HTSize; ++probes)
    {
        if (table[index] == EMPTY)
        {
            return -1;
        }

        if (table[index] == key)
        {
            return index;
        }

        index = (index + 1) % HTSize;
    }

    return -1;
}

// ==========================================================
// CHAINING HASH TABLE
// ==========================================================

struct nodeType {
    int info;
    nodeType* link;
};

class chainHashTable {
public:
    chainHashTable(int size = 7);
    ~chainHashTable();

    chainHashTable(const chainHashTable&) = delete;
    chainHashTable& operator=(const chainHashTable&) = delete;

    int hashFunction(int key) const {
        return key % HTSize;
    }

    int size() const {
        return length;
    }

    void print() const;

    void insert(int key);
    bool search(int key) const;

protected:
    int HTSize;
    int length;
    nodeType** table;
};

chainHashTable::chainHashTable(int size)
{
    HTSize = (size > 0) ? size : 7;
    length = 0;

    table = new nodeType*[HTSize];

    for (int i = 0; i < HTSize; ++i)
    {
        table[i] = nullptr;
    }
}

chainHashTable::~chainHashTable()
{
    for (int i = 0; i < HTSize; ++i)
    {
        nodeType* current = table[i];

        while (current != nullptr)
        {
            nodeType* temp = current;
            current = current->link;
            delete temp;
        }
    }

    delete[] table;
}

void chainHashTable::print() const
{
    for (int i = 0; i < HTSize; ++i)
    {
        cout << "[" << i << "]: ";

        for (nodeType* p = table[i];
             p != nullptr;
             p = p->link)
        {
            cout << p->info << " -> ";
        }

        cout << "nullptr" << endl;
    }
}

// Q6 - Insert with chaining
void chainHashTable::insert(int key)
{
    int index = hashFunction(key);
    nodeType* current = table[index];

    while (current != nullptr)
    {
        if (current->info == key)
        {
            cerr << "Duplicate key\n";
            return;
        }

        current = current->link;
    }

    table[index] = new nodeType{key, table[index]};
    ++length;
}

// Q7 - Search with chaining
bool chainHashTable::search(int key) const
{
    nodeType* current = table[hashFunction(key)];

    while (current != nullptr)
    {
        if (current->info == key)
        {
            return true;
        }

        current = current->link;
    }

    return false;
}

// ==========================================================
// EXAMPLE MAIN
// ==========================================================

#ifndef AUTOGRADING
int main()
{
    cout << "=== Q1-Q3: searching a sorted list of 1000 numbers ==="
         << endl;

    const int N = 1000;
    int list[N];

    for (int i = 0; i < N; ++i)
    {
        list[i] = 3 * i;
    }

    int targets[] = {2997, 1500, 1501};

    for (int item : targets)
    {
        cout << "search " << item << ":" << endl;

        int c = 0;

        try
        {
            int idx = seqSearch(list, N, item, c);

            cout << "  sequential    -> index "
                 << idx << ", " << c
                 << " comparisons" << endl;
        }
        catch (const exception& e)
        {
            cout << "  " << e.what() << endl;
        }

        try
        {
            int idx = binarySearch(list, N, item, c);

            cout << "  binary        -> index "
                 << idx << ", " << c
                 << " comparisons" << endl;
        }
        catch (const exception& e)
        {
            cout << "  " << e.what() << endl;
        }

        try
        {
            int idx = interpolationSearch(list, N, item, c);

            cout << "  interpolation -> index "
                 << idx << ", " << c
                 << " comparisons" << endl;
        }
        catch (const exception& e)
        {
            cout << "  " << e.what() << endl;
        }
    }

    cout << "\n=== Q4-Q5: linear probing (HTSize = 13) ==="
         << endl;

    try
    {
        hashTable ht(13);

        int keys[] = {18, 41, 22, 44, 59, 32, 31, 73};

        for (int k : keys)
        {
            ht.insert(k);

            cout << "insert " << k
                 << " (hash " << ht.hashFunction(k)
                 << ")" << endl;
        }

        ht.print();

        cout << "search 31 -> index "
             << ht.search(31) << endl;

        cout << "search 99 -> index "
             << ht.search(99) << endl;
    }
    catch (const exception& e)
    {
        cout << e.what() << endl;
    }

    cout << "\n=== Q6-Q7: chaining (HTSize = 7) ==="
         << endl;

    try
    {
        chainHashTable ch(7);

        int keys[] = {50, 700, 76, 85, 92, 73, 101};

        for (int k : keys)
        {
            ch.insert(k);
        }

        ch.print();

        cout << "search 85 -> "
             << (ch.search(85) ? "true" : "false")
             << endl;

        cout << "search 99 -> "
             << (ch.search(99) ? "true" : "false")
             << endl;
    }
    catch (const exception& e)
    {
        cout << e.what() << endl;
    }

    cout << "\n=== DONE ===  (push to GitHub to see your score)"
         << endl;

    return 0;
}
#endif
