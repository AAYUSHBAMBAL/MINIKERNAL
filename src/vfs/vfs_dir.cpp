#include "vfs_dir.h"

Directory::Directory(
    const std::string& directoryName,
    VFSNode* parentNode
)
    : VFSNode(
        directoryName,
        VFSNodeType::DIRECTORY,
        parentNode
    )
{
}

Directory::~Directory()
{
    for (VFSNode* child : children)
    {
        delete child;
    }

    children.clear();
}

bool Directory::addChild(VFSNode* child)
{
    if (child == nullptr)
    {
        return false;
    }

    // Do not allow duplicate names
    if (hasChild(child->getName()))
    {
        return false;
    }

    child->setParent(this);

    children.push_back(child);

    return true;
}

bool Directory::removeChild(
    const std::string& childName
)
{
    for (auto it = children.begin();
         it != children.end();
         ++it)
    {
        if (*it != nullptr &&
            (*it)->getName() == childName)
        {
            children.erase(it);
            return true;
        }
    }

    return false;
}

VFSNode* Directory::findChild(
    const std::string& childName
)
{
    for (VFSNode* child : children)
    {
        if (child != nullptr &&
            child->getName() == childName)
        {
            return child;
        }
    }

    return nullptr;
}

const VFSNode* Directory::findChild(
    const std::string& childName
) const
{
    for (const VFSNode* child : children)
    {
        if (child != nullptr &&
            child->getName() == childName)
        {
            return child;
        }
    }

    return nullptr;
}

const std::vector<VFSNode*>&
Directory::getChildren() const
{
    return children;
}

bool Directory::hasChild(
    const std::string& childName
) const
{
    return findChild(childName) != nullptr;
}

int Directory::getChildCount() const
{
    return static_cast<int>(children.size());
}