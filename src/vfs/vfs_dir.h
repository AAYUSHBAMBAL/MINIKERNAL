#ifndef VFS_DIRECTORY_H
#define VFS_DIRECTORY_H

#include "vfs_node.h"
#include <vector>
#include <string>

class Directory : public VFSNode
{
private:
    // Nodes contained inside this directory
    std::vector<VFSNode*> children;

public:
    // Constructor
    Directory(
        const std::string& directoryName,
        VFSNode* parentNode = nullptr
    );

    // Destructor
    ~Directory() override;

    // Add a child node
    bool addChild(VFSNode* child);

    // Remove a child node (does not delete memory of child, caller manages or deletes)
    bool removeChild(const std::string& childName);

    // Find a child by name
    VFSNode* findChild(const std::string& childName);
    const VFSNode* findChild(const std::string& childName) const;

    // Get all children
    const std::vector<VFSNode*>& getChildren() const;

    // Check whether a child exists
    bool hasChild(const std::string& childName) const;

    // Number of children
    int getChildCount() const;
};

#endif // VFS_DIRECTORY_H