#ifndef VFS_H
#define VFS_H

#include "vfs_dir.h"
#include "vfs_file.h"
#include <string>
#include <vector>

class VFS
{
private:
    // Root directory of the filesystem
    Directory* root;

    // Directory in which the user currently is
    Directory* currentDirectory;

    // Find a node using a path
    VFSNode* resolvePath(const std::string& path) const;

    // Find a directory using a path
    Directory* resolveDirectory(const std::string& path) const;

    // Split a path into individual components
    std::vector<std::string> splitPath(const std::string& path) const;

    // Recursive helper for printing visual tree
    void printTreeRecursive(const Directory* dir, const std::string& prefix) const;

public:
    // Constructor & Destructor
    VFS();
    ~VFS();

    // Reset filesystem
    void initialize();
    void reset();

    // Directory operations
    bool createDirectory(const std::string& name);
    bool removeDirectory(const std::string& name);
    bool changeDirectory(const std::string& path);
    void listDirectory(const std::string& path = "") const;
    void printTree() const;

    // File operations
    bool createFile(const std::string& name);
    bool removeFile(const std::string& name);
    bool removeNode(const std::string& name); // removes either file or empty dir

    // Read/write files
    bool writeFile(const std::string& path, const std::string& content);
    bool appendFile(const std::string& path, const std::string& content);
    bool readFile(const std::string& path) const;

    // Lookup & Current Path
    VFSNode* find(const std::string& path) const;
    std::string getCurrentPath() const;
    Directory* getCurrentDirectory() const;
    Directory* getRoot() const;
};

#endif // VFS_H