#include "Heap.h"
#include <algorithm>


void FileHeap::heapifyUp(int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (!compare(data[i], data[p])) break;
        swap(data[i], data[p]);
        i = p;
    }
}

void FileHeap::heapifyDown(int i) {
    int size = data.size();
    while (true) {
        int largest = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        
        if (l < size && compare(data[l], data[largest])) {
            largest = l;
        }
        
        if (r < size && compare(data[r], data[largest])) {
            largest = r;
        }
        
        if (largest == i) break;
        
        std::swap(data[i], data[largest]);
        i = largest;
    }
}

bool FileHeap::compare(const FileEntry& a, const FileEntry& b) {  //comparison based on mode as we cant directly compare FileEntry
    if (sort_time) {
        // For RECENT FILES
        if (max_heap) {
            return a.file_ptr->last_modified > b.file_ptr->last_modified;
        } else {
            return a.file_ptr->last_modified < b.file_ptr->last_modified;
        }
    } else {
        // For version comparison (BIGGEST TREES)
        if (max_heap) {
            return a.file_ptr->total_versions > b.file_ptr->total_versions;
        } else {
            return a.file_ptr->total_versions < b.file_ptr->total_versions;
        }
    }
}

void FileHeap::push(const FileEntry& entry) {
    data.push_back(entry);
    heapifyUp(data.size() - 1);
}

FileEntry FileHeap::pop() {
    if (data.empty()) {
        throw runtime_error("Heap is empty");  //throw keyword is used to signal that an exceptional condition has occurred 
    }
    
    FileEntry result = data[0];
    data[0] = data.back();
    data.pop_back();
    
    if (!data.empty()) {
        heapifyDown(0);
    }
    
    return result;
}

void FileHeap::heapSort(vector<FileEntry>& arr, bool time) {
    if (arr.size() <= 1) return;

    FileHeap heap(true, time);  
    
    for (const auto& entry : arr) {
        heap.push(entry);
    }

    arr.clear();
    while (!heap.empty()) {
        arr.push_back(heap.pop());
    }
}