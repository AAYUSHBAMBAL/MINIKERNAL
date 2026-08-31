#include "vfs_node.h"

VFSNode::VFSNode(
    const std::string& nodeName,
    VFSNodeType nodeType,
    VFSNode* parentNode
)
    : name(nodeName), type(nodeType), parent(parentNode)
{
}

VFSNode::~VFSNode()
{
}

const std::string& VFSNode::getName() const
{
    return name;
}

VFSNodeType VFSNode::getType() const
{
    return type;
}

VFSNode* VFSNode::getParent() const
{
    return parent;
}

void VFSNode::setName(const std::string& nodeName)
{
    name = nodeName;
}

void VFSNode::setParent(VFSNode* parentNode)
{
    parent = parentNode;
}

bool VFSNode::isFile() const
{
    return type == VFSNodeType::FILE;
}

bool VFSNode::isDirectory() const
{
    return type == VFSNodeType::DIRECTORY;
}
