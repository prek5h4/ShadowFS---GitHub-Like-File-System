#ifndef HASHMAP_H
#define HASHMAP_H

#include <string>
#include <vector>
#include "File.h"
using namespace std;

class HashMap {
    static const int TABLE_SIZE = 37; // small prime number
    struct Entry { string key; File* value; };  //key-value pair
    vector<Entry> table[TABLE_SIZE];    

    int hashfn(const string& key);   

public:
    void insert(const string& key, File* value);
    File** find(const string& key);
    vector<pair<string, File*>> getAllEntries();   //to get all entries in the hashmap
};

#endif
