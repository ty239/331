#include <iostream>
#include <fstream>
#include <string>
#include "hashTableType.hpp"
#include "unorderedLinkedList.h"
#include "linkedListType.h"
#include "linkedListIterator.h"
#include "nodeType.h"

using namespace std;

struct recordType
{
    int studentId;

    bool operator==(const recordType& other) const
    {
        return studentId == other.studentId;
    }
};

int main()
{
    hashTableType<recordType> hashTable(10); // 10 buckets to force collisions
    ifstream infile("hashThis.txt");

    if (!infile)
    {
        cerr << "Error: Cannot open hashThis.txt" << endl;
        return 1;
    }

    recordType rec;
    while (infile >> rec.studentId)
    {
        hashTable.insert(rec);
    }

    infile.close();

    cout << "\n=== HASH TABLE OUTPUT ===\n";
    hashTable.print();

    return 0;
}
