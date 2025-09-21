#ifndef FILE_H
#define FILE_H

#include <string>
#include <map>
#include "TreeNode.h"
using namespace std;
//struct of File as given in the project description
struct File {
    string name;
    TreeNode* root;
    TreeNode* active_version;
    int next_version_id;
    int total_versions;
    time_t last_modified;
    map<int, TreeNode*> version_map; // quick lookup by version id
};

#endif