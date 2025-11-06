#pragma once
//
//  hashTableType.hpp
//  hashTableApp
//
//  Created by Jose Ramon Santos on 10/22/23.
//

#ifndef hashTableType_h
#define hashTableType_h

#include <stdio.h>
#include <iostream>
#include "arrayListType.h"
using namespace std;

template <class elemType>
class hashTableType : public arrayListType<elemType>
{
public:
    int hash(const elemType&, int);
    //Hash function using the key part of elemType and returns
    //hash value
    int search(const elemType& item);
    //Search function that uses the hash function

    void insert(int hashIndex, const elemType& rec);
    //Function to insert into the hash table
    //Postcondition:
    bool isItemAtEqual(int location, const elemType& item) const;
    //Function to determine whether the item is the same as the item in the list at the position specified by
    //Postcondition: Returns true if list[location] is the same as the item;
    //    otherwise, returns false;

    void print() const;
    //Function to output the elements of the list.
    //Postcondition: Elements of the list are output on the standard output device.

    hashTableType();
    //default constructor maxSize = 100

    hashTableType(int);
    //constructor
    //Postcondition: Create the arrays list and indexStatusList;
    //    initialize the array indexStatusList to 0; length = 0;
    //    HTSize = size; and the default array size is 101.

    ~hashTableType();
protected:
    int* indexStatusList; //pointer to array of indexStatusList
    int keyLength;
};

template <class elemType>
int hashTableType<elemType>::hash(const elemType& rec, int keyLength)
{
    string insertKey = to_string(rec.studentId);
    int sum = 0;
    for (int j = 0; j < keyLength; j++)
        sum = sum + static_cast<int>(insertKey[j]);
    return (sum % arrayListType<elemType>::maxSize);
}

template <class elemType>
void hashTableType<elemType>::insert(int hashIndex, const elemType& rec)
{
    int pCount;
    int inc;

    pCount = 0;
    inc = 1;

    while (indexStatusList[hashIndex] == 1 &&
        arrayListType<elemType>::list[hashIndex].studentId != rec.studentId &&
        pCount < arrayListType<elemType>::maxSize / 2)
    {
        pCount++;
        hashIndex = (hashIndex + inc) % arrayListType<elemType>::maxSize;
        inc = inc + 2;
    }
    if (indexStatusList[hashIndex] != 1)
    {
        arrayListType<elemType>::list[hashIndex] = rec;
        indexStatusList[hashIndex] = 1;
        arrayListType<elemType>::length++;
    }
    else if (arrayListType<elemType>::list[hashIndex].studentId == rec.studentId)
        cerr << "Error: No duplicates are allowed." << endl;
    else
        cerr << "Error: The table is full."
        << "Unable to resolve the collision." << endl;
}

template <class elemType>
bool hashTableType<elemType>::isItemAtEqual(int location, const elemType& item) const
{
    return(arrayListType<elemType>::list[location] == item);
};


template <class elemType>
void hashTableType<elemType>::print() const
{

    for (int i = 0; i < arrayListType<elemType>::length; i++)
        std::cout << fixed << setw(7) << setfill('0')
        << arrayListType<elemType>::list[i].studentId
        << " " << arrayListType<elemType>::list[i].studentName << endl;
    cout << endl;
};

template <class elemType>
int hashTableType<elemType>::search(const elemType& item)
{
    cout << "hashTable search in hashTableType.h called." << endl;
    int loc;
    bool found = false;
    loc = hashTableType<elemType>::hash(item, keyLength);
    int n = 0;
    for (loc = 0; loc < arrayListType<elemType>::length; loc++)
    {
        cout << "..Display operational count for Big-O(" << n++ << ")" << endl;
        if (arrayListType<elemType>::list[loc].studentId == item.studentId)
        {
            found = true;
            break;
        }
    }
    if (found)
        return loc;
    else
        return -1;
}

/*    template <class elemType>
    void arrayListType<elemType>::print() const
    {
        for (int i = 0; i < length; i++)
            std::cout << list[i] << " ";
        cout << endl;
    };
*/

template <class elemType>
hashTableType<elemType>::hashTableType() :arrayListType<elemType>::arrayListType()
{
    //Default size is 100
    arrayListType<elemType>::maxSize = 100;

    arrayListType<elemType>::length = 0;

    indexStatusList = new int[arrayListType<elemType>::maxSize];
    assert(arrayListType<elemType>::list != NULL);   // research this
}

template <class elemType>
hashTableType<elemType>::hashTableType(int size) :arrayListType<elemType>::arrayListType(size)
{
    if (size < 0)
    {
        cerr << "The array size must be positive.  Creating "
            << "an array of size 100. " << endl;
        arrayListType<elemType>::maxSize = 100;
    }
    else
        arrayListType<elemType>::maxSize = size;

    arrayListType<elemType>::length = 0;

    indexStatusList = new int[arrayListType<elemType>::maxSize];
}

template <class elemType>
hashTableType<elemType>::~hashTableType()
{

}

#endif /* hashTableType_hpp */
