#include "FileSystem.h"
#include <ctime>

// CREATE <filename>
    void FileSystem::createFile(string filename) {
        if (files.find(filename)) {
            std::cout << "File already exists.\n";
            return;
        }
        File* newFile = new File();
        newFile->name = filename;   
        newFile->next_version_id = 1;    
        newFile->total_versions = 1;    
        newFile->last_modified = time(0);  //current time
        // Initialize root version
        TreeNode* root = new TreeNode();  //initial version
        root->version_id = 0;
        root->content = "";
        root->message = "";
        root->created = time(0);
        root->snapshot_ts = 0;
        root->parent = nullptr;
        
        newFile->root = root;  
        newFile->active_version = root;
        newFile->version_map[0] = root;   //map version id to TreeNode
        files.insert(filename, newFile);
        std::cout << "File with name: '" << filename << "' created.\n";
    }

// READ <filename>
    void FileSystem::readFile(string filename) {
        File** f = files.find(filename);
        if(!f) { cout << "File not found.\n"; return; }
        cout << "Content of "<< filename<< ": " << (*f)->active_version->content << endl;
    }

// INSERT <filename> <content>
    void FileSystem::insertContent(string filename, string content) {
        File** f = files.find(filename);  //double pointer to modify the actual pointer in hashmap
        if(!f) { 
            cout << "File not found.\n"; 
            return; 
        }
        File* file = *f;   //dereference to get actual pointer
        TreeNode* cur = file->active_version;  //current active version

        if(cur->snapshot_ts == 0) {
            cur->content += content;  //if not snapshoted, modify in place
        } else {
            TreeNode* node = new TreeNode();
            node->version_id = file->next_version_id++;
            node->content = cur->content + content;
            node->created = time(0);
            node->snapshot_ts = 0;
            node->parent = cur;
            cur->children.push_back(node);
            file->active_version = node;
            file->version_map[node->version_id] = node;
            file->total_versions++;
        }
        file->last_modified = time(0);
        cout << "Inserted.\n";
    }

// UPDATE <filename> <content>
    void FileSystem::updateContent(string filename, string content) {
        File** f = files.find(filename);
        if(!f) { cout << "File not found.\n"; return; }
        File* file = *f;
        TreeNode* cur = file->active_version;

        if(cur->snapshot_ts == 0) {
            cur->content = content;  //if not snapshoted, modify in place
        } else {
            TreeNode* node = new TreeNode();
            node->version_id = file->next_version_id++;
            node->content = content;
            node->created = time(0);
            node->snapshot_ts = 0;
            node->parent = cur;
            cur->children.push_back(node);
            file->active_version = node;
            file->version_map[node->version_id] = node;
            file->total_versions++;
        }
        file->last_modified = time(0);
        cout << "Updated.\n";
    }

// SNAPSHOT <filename> <message>
    void FileSystem::snapshotFile(string filename, string message) {
        File** f = files.find(filename);
        if(!f) { cout << "File not found.\n"; return; }
        File* file = *f;
        TreeNode* cur = file->active_version;

        if(cur->snapshot_ts != 0) {
            cout << "Already snapshoted.\n";
            return;
        }
        cur->message = message;
        cur->snapshot_ts = time(0);
        file->last_modified = time(0);  
        cout << "Snapshoted.\n";
    }

// ROLLBACK <filename> <versionID>
    void FileSystem::rollbackFile(string filename, int versionID) {
        File** f = files.find(filename);
        if(!f) { cout << "File not found.\n"; return; }
        File* file = *f;

        if (versionID == -1) {
            if (file->active_version->parent) {
            file->active_version = file->active_version->parent;  //rollback to parent if no version id given
            } else {
            cout << "No parent present.\n";
            return;
            }
        } else {
            auto it = file->version_map.find(versionID);  //find version in map
            if (it != file->version_map.end()) {
            file->active_version = it->second;  //set active version to found version
            } else {
            cout << "Version id not found.\n";
            return;
            }
        }
        cout << "Rolled back to version " << file->active_version->version_id << endl;  
    }

// HISTORY <filename>
    void FileSystem::showHistory(string filename) {
        File** f = files.find(filename);
        if(!f){
            cout << "File does not exist." << endl;
            return;
        }
        File* file = *f;
        cout << "Snapshoted history for " << filename << ":" << endl;
        
        bool hasSnapshots = false;
        for(int id = 0; id < file->next_version_id; id++) {
            if(file->version_map.find(id) != file->version_map.end()) {  
                TreeNode* version = file->version_map[id];              //check if version id exists
                if(version->snapshot_ts != 0) {
                    cout << "Version ID: " << version->version_id 
                         << ", Timestamp: " << ctime(&(version->snapshot_ts)) 
                         << ", Message: " << version->message << endl;
                    hasSnapshots = true;
                }
            }
        }
        if(!hasSnapshots) {
            cout << "No snapshots found." << endl;
        }
            }
        
// ACTIVE VER <filename> (for debugging)
    void FileSystem::showActiveVersion(string filename) {
        File** f = files.find(filename);
        if(!f) { cout << "File not found.\n"; return; }
        File* file = *f;
        cout << "Active version: " << file->active_version->version_id <<endl;
    }

// RECENT FILES <num> 
   void FileSystem::recentFiles(int num) {
    vector<FileEntry> all_files;
    auto all = files.getAllEntries();
    
    for (auto& pair : all) {
        all_files.push_back(FileEntry(pair.first, pair.second));  //create FileEntry for each file
    }
    
    if (all_files.empty()) {
        cout << "No files present.\n";
        return;
    }

    FileHeap::heapSort(all_files, true); //sort by time using implemented heapsort
    
    cout << "Recent files:\n";
    int count = min(num, (int)all_files.size()); //in case num > total files
    for (int i = 0; i < count; i++) {
        cout << all_files[i].filename << ", Last Modified: " 
             << ctime(&(all_files[i].file_ptr->last_modified));
    }
}

// BIGGEST TREES <num>
    void FileSystem::biggestTrees(int num) {
    vector<FileEntry> all_files;
    auto all = files.getAllEntries();
    
    for (auto& pair : all) {
        all_files.push_back(FileEntry(pair.first, pair.second));
    }
    
    if (all_files.empty()) {
        cout << "No files.\n";
        return;
    }
    FileHeap::heapSort(all_files, false);   //sort by version count using implemented heapsort
    
    cout << "Biggest trees:\n";
    int count = min(num, (int)all_files.size());
    for (int i = 0; i < count; i++) {
        cout << all_files[i].filename << ": " 
             << all_files[i].file_ptr->total_versions << " versions\n";
    }
}
    
// HELP
    void FileSystem::showHelp() {
        cout << "\n TIME TRAVELLING FILE SYSTEM COMMANDS" << endl;
        cout << "File Operations:" << endl;
        cout << "  CREATE <filename> - Create a new file" << endl;
        cout << "  READ <filename> - Read file content" << endl;
        cout << "  INSERT <filename> <content> - Append content to file" << endl;
        cout << "  UPDATE <filename> <content> - Replace file content" << endl;
        cout << "\nVersion Control:" << endl;
        cout << "  SNAPSHOT <filename> <msg> - Create snapshot with message" << endl;
        cout << "  ROLLBACK <filename> <ver id> - Rollback to parent (leave version blank) or specific version" << endl;
        cout << "  HISTORY <filename> - Show snapshoted history" << endl;
        cout << "  STATUS <filename> - Show active version info" << endl;
        cout << "\nSystem Analytics:" << endl;
        cout << "  RECENT <num> - List <num> recent files by modification" << endl;
        cout << "  BIGGEST <num> - List largest <num> files by version count" << endl;
        cout << "\nOther:" << endl;
        cout << "  HELP - Show this help block" << endl;
        cout << "  EXIT/QUIT - Exit the system" << endl;
    }

// Command processor
    void FileSystem::processCommand(const string& cmdline) {
        stringstream ss(cmdline);
        string cmd;
        ss >> cmd;  //string stream to parse command and arguments
        // Convert command to uppercase
        transform(cmd.begin(), cmd.end(), cmd.begin(), ::toupper);

        if (cmd == "CREATE") {
            string filename;
            ss >> filename;
            createFile(filename);
        }
        else if (cmd == "READ") {
            string filename;
            ss >> filename;
            readFile(filename);
        }
        else if (cmd == "INSERT") {
            string filename, content;
            ss >> filename;
            getline(ss, content);
            if (!content.empty() && content[0] == ' ') content = content.substr(1);
            insertContent(filename, content);
        }
        else if (cmd == "UPDATE") {
            string filename, content;
            ss >> filename;
            getline(ss, content);
            if (!content.empty() && content[0] == ' ') content = content.substr(1);
            updateContent(filename, content);
        }
        else if (cmd == "SNAPSHOT") {
            string filename, message;
            ss >> filename;
            getline(ss, message);
            if (!message.empty() && message[0] == ' ') message = message.substr(1);
            snapshotFile(filename, message);
        }
        else if (cmd == "ROLLBACK") {
            string filename, versionStr;
            ss >> filename >> versionStr;
            if (versionStr.empty()) {
                rollbackFile(filename);
            } else {
                rollbackFile(filename, stoi(versionStr));
            }
        }
        else if (cmd == "HISTORY") {
            string filename;
            ss >> filename;
            showHistory(filename);
        }
        else if (cmd == "STATUS") {
            string filename;
            ss >> filename;
            showActiveVersion(filename);
        }
        else if (cmd == "RECENT") {
            int num;
            ss >> num;
            recentFiles(num);
        }
        else if (cmd == "BIGGEST") {
            int num;
            ss >> num;
            biggestTrees(num);
        }
        else if (cmd == "HELP") {
            showHelp();
        }
        else if (cmd == "EXIT" || cmd == "QUIT") {
            exit(0);
        }
        else {
            cout << "Unknown command, please input 'HELP' for more information on commands available\n";
        }
    }