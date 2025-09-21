#include "HashMap.h"

int HashMap::hashfn(const string& key) {
    int h = 0;
    for(char c : key) h = (h*31 + c) % TABLE_SIZE;   //used 31 as it is an odd prime number
    return h;
}

void HashMap::insert(const string& key, File* value) {
    int id = hashfn(key);                         //hashing to get index
    for(auto &ele : table[id]) {
        if(ele.key == key) { 
            ele.value = value; //if key already present, update value
            return; 
        }
    }
    table[id].push_back({key,value});            //if key not found, insert new entry
}

File** HashMap::find(const string& key) {
    int id = hashfn(key);
    for(auto &ele : table[id]) {
        if(ele.key == key) {
        return &ele.value;   //return address of value pointer
        }
    }
    return nullptr;
}

vector<pair<string, File*>> HashMap::getAllEntries() { 
    vector<pair<string, File*>> all;
    for(int i=0;i<TABLE_SIZE;i++) {
        for(auto &ele : table[i]) all.push_back({ele.key,ele.value}); //collect all entries
    }
    return all;
}
