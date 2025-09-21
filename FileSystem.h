#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include <string>
#include <sstream>
#include <algorithm>
#include <iostream>
#include "HashMap.h"
#include "File.h"
#include "Heap.h"
using namespace std;

class FileSystem {
private:
    HashMap files;

public: // public methods to be implemented as givenn in the project description including new ones like showHelp and processCommand
    void createFile(string filename);
    void readFile(string filename);
    void insertContent(string filename, string content);
    void updateContent(string filename, string content);
    void snapshotFile(string filename, string message);
    void rollbackFile(string filename, int versionID = -1);
    void showHistory(string filename);
    void showActiveVersion(string filename);
    void recentFiles(int num);
    void biggestTrees(int num);
    void showHelp();
    void processCommand(const string& cmdline);
};

#endif
