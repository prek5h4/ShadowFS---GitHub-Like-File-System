
# Time Travelling File System

This project is a C++ implementation of a version control system that allows you to create files, track their history through snapshots, and travel between different versions. This system maintains a tree structure of file versions where each snapshot creates a new node in the version tree.

## Features

- **File Management**: Create, read, insert, and update file content
- **Version Control**: Create snapshots with messages and rollback to previous versions
- **History Tracking**: View snapshoted history of files with timestamps
- **Analytics**: Find recently modified files and files with the most versions
- **Interactive CLI**: Real-time command processing with user-friendly interface

## Architecture Overview

- **FileSystem**: Main class handling command processing and file operations
- **HashMap**: Custom hash table for efficient file storage and retrieval
- **File**: Represents a file with its version tree and metadata
- **TreeNode**: Represents individual versions in the version tree
- **Version Tree**: Each file maintains a tree of versions where snapshots create permanent nodes
- **FileHeap**: Custom heap implementation for efficient sorting operations used in analytics

## File Structure 
├── assign1.cpp          # Main program entry point

├── FileSystem.h/.cpp    # Core file system implementation

├── HashMap.h/.cpp       # Custom hash table implementation  

├── Heap.h/.cpp          # Custom heap implementation for sorting

├── File.h               # File structure definition

├── TreeNode.h           # Version tree node structure

├── build.sh             # Build script

└── README.md            # This documentation

## Building the Project

### Prerequisites
- C++ compiler with C++17 support (g++ recommended)
- Unix-like environment (Linux/macOS) or Windows with WSL

### Build Instructions

1. **Using the build script (recommended):**
   ```bash
   chmod +x build.sh
   ./build.sh
   ```

2. **Manual compilation:**
   ```bash
   g++ -std=c++17 -Wall -Wextra -O2 assign1.cpp FileSystem.cpp HashMap.cpp -o assign1
   ```

## Running the Application

After building, run the executable:
```bash
./assign1
```

You'll see the welcome message:
```
Time Travelling File System
Input HELP for commands.
>> 
```

## Important Notes

1. **Snapshots are Required**: Only snapshoted versions can be rolled back to and appear in history
2. **Tree Structure**: Each file contains a tree of versions, =having for branching version histories
3. **Active Version**: Only one version per file is active at any time
4. **Memory Management**: The system manages memory for version trees automatically
5. **Case Insensitive Commands**: All commands are case-insensitive (CREATE, create, Create all work)

## Data Structure Performance

1. **File Lookup**: O(1) average time using custom HashMap
2. **Version Lookup**: O(1) time using version_map within each file
3. **Analytics Sorting**: O(n log n) time using custom heap implementation
4. **Memory Management**: Automatic cleanup of version trees

## Command Reference

### File Operations

#### CREATE \<filename>
Creates a new file with the specified name.

#### READ \<filename>
Displays the current content of the file.

#### INSERT \<filename> \<content>
Appends content to the end of the file.

#### UPDATE \<filename> \<content>
Replaces the entire file content with new content.

### Version Control

#### SNAPSHOT \<filename> \<message>
Creates a snapshot of the current file state with a descriptive message.

**Note**: A version must be snapshoted before you can rollback to it. Only snapshoted versions appear in history.

#### ROLLBACK \<filename> [\<version_id>]
Rolls back to a previous version.

#### HISTORY \<filename>
Shows the snapshoted history of a file with timestamps and messages.

#### STATUS \<filename>
Shows the currently active version ID of the file.

### System Analytics

#### RECENT \<num>
Lists the most recently modified files (sort by heap).

#### BIGGEST \<num>
Lists files with the most versions (sorted using heaps).

### System Commands

#### HELP
Displays all available commands with their descriptions.

#### EXIT or QUIT
Exits the application.

## Error Handling

The system provides clear error messages for common issues:
- File not found
- Attempting to snapshot an already snapshoted version
- Invalid version IDs
- Missing parent versions

## Troubleshooting

If you encounter build issues:
1. Make sure you have a C++17 compatible compiler
2. Check that all source files are present in the same directory
3. Verify file permissions for the build script

For runtime issues:
1. Use `HELP` command to see available commands
2. Check file names for typos
3. Ensure files are created before performing operations on them

