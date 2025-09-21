#ifndef HEAP_H
#define HEAP_H

#include "File.h"
#include <vector>
#include <string>
#include <ctime>
#include <stdexcept>

struct FileEntry {
    std::string filename;
    File* file_ptr;
    
    FileEntry(const std::string& name, File* ptr) : filename(name), file_ptr(ptr) {}
};

class FileHeap {
private:
    std::vector<FileEntry> data;
    bool max_heap;
    bool sort_time;  // true for time, false for version count
    void heapifyUp(int i);
    void heapifyDown(int i);
    bool compare(const FileEntry& a, const FileEntry& b);
    
public:
    FileHeap(bool max_heap = true, bool time = true) 
        : max_heap(max_heap), sort_time(time) {}   //default max-heap by time
    void push(const FileEntry& entry);            
    FileEntry pop();
    bool empty() const { return data.empty(); }    //check if heap is empty
    void clear() { data.clear(); }                 //clear heap data
    
    static void heapSort(std::vector<FileEntry>& arr, bool time = true);  //static method for heapsort
};

#endif

