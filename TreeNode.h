#ifndef TREENODE_H
#define TREENODE_H

#include <string>
#include <vector>
#include <ctime>
using namespace std;
//struct of TreeNode as given in the project description
struct TreeNode {
    int version_id;
    string content;
    string message;       // snapshot message if any
    time_t created;
    time_t snapshot_ts;   // 0 if not a snapshot
    TreeNode* parent;
    vector<TreeNode*> children;

};

#endif
