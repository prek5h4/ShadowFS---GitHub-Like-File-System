#include "FileSystem.h"


int main() {
    FileSystem filesys;
    cout << "Time Travelling File System\n";
    cout << "Input HELP for commands.\n";

    string line;
    while(true) {
        cout << ">> ";
        getline(cin,line);
        if(line.empty()) continue;
        filesys.processCommand(line);  //process input fed by user
    }
    return 0;
}
