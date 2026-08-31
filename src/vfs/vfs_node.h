#ifndef VFS_NODE_H
#define VFS_NODE_H

#include <iostream>
#include <string>

enum class VFSNodeType {
    FILE,
    DIRECTORY
};

// Typedef for backwards compatibility
using VFS_Node_Type = VFSNodeType;

class VFSNode {
protected:
    std::string name;
    VFSNodeType type;
    VFSNode* parent;

public:
    VFSNode(
        const std::string& nodeName,
        VFSNodeType nodeType,
        VFSNode* parentNode = nullptr
    );

    virtual ~VFSNode();

    // Getters
    const std::string& getName() const;
    const std::string& getname() const { return getName(); } // Compatibility alias

    VFSNodeType getType() const;
    VFSNode* getParent() const;

    // Setters
    void setName(const std::string& nodeName);
    void setParent(VFSNode* parentNode);

    // Type checks
    bool isFile() const;
    bool isDirectory() const;
};

// Typedef for backwards compatibility
using VFSnode = VFSNode;

#endif // VFS_NODE_H