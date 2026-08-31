#include "vfs.h"
#include <iostream>
#include <sstream>
#include <iomanip>

VFS::VFS()
    : root(nullptr), currentDirectory(nullptr)
{
    initialize();
}

VFS::~VFS()
{
    delete root;
}

void VFS::initialize()
{
    delete root;
    root = new Directory("/");
    currentDirectory = root;
}

void VFS::reset()
{
    initialize();
}

std::vector<std::string> VFS::splitPath(const std::string& path) const
{
    std::vector<std::string> parts;
    std::stringstream stream(path);
    std::string part;

    while (std::getline(stream, part, '/'))
    {
        if (!part.empty())
        {
            parts.push_back(part);
        }
    }

    return parts;
}

VFSNode* VFS::resolvePath(const std::string& path) const
{
    if (path.empty())
    {
        return currentDirectory;
    }

    VFSNode* current = (path[0] == '/') ? static_cast<VFSNode*>(root) : static_cast<VFSNode*>(currentDirectory);
    std::vector<std::string> parts = splitPath(path);

    for (const std::string& part : parts)
    {
        if (part == ".")
        {
            continue;
        }

        if (part == "..")
        {
            if (current->getParent() != nullptr)
            {
                current = current->getParent();
            }
            continue;
        }

        if (!current->isDirectory())
        {
            return nullptr;
        }

        Directory* directory = static_cast<Directory*>(current);
        current = directory->findChild(part);

        if (current == nullptr)
        {
            return nullptr;
        }
    }

    return current;
}

Directory* VFS::resolveDirectory(const std::string& path) const
{
    VFSNode* node = resolvePath(path);
    if (node == nullptr || !node->isDirectory())
    {
        return nullptr;
    }
    return static_cast<Directory*>(node);
}

bool VFS::createDirectory(const std::string& name)
{
    if (name.empty() || name == "." || name == "..")
    {
        return false;
    }

    Directory* parentDir = currentDirectory;
    std::string dirName = name;

    size_t lastSlash = name.find_last_of('/');
    if (lastSlash != std::string::npos)
    {
        std::string parentPath = name.substr(0, lastSlash);
        dirName = name.substr(lastSlash + 1);

        if (parentPath.empty()) parentDir = root;
        else parentDir = resolveDirectory(parentPath);

        if (parentDir == nullptr || dirName.empty() || dirName == "." || dirName == "..")
        {
            return false;
        }
    }

    if (parentDir->hasChild(dirName))
    {
        return false;
    }

    Directory* directory = new Directory(dirName, parentDir);
    if (!parentDir->addChild(directory))
    {
        delete directory;
        return false;
    }

    return true;
}

bool VFS::removeDirectory(const std::string& name)
{
    if (name.empty() || name == "." || name == "/")
    {
        return false;
    }

    VFSNode* node = resolvePath(name);
    if (node == nullptr || !node->isDirectory())
    {
        return false;
    }

    Directory* directory = static_cast<Directory*>(node);
    if (directory == root || directory == currentDirectory)
    {
        return false; // Cannot remove root or current directory
    }

    // Do not remove a non-empty directory
    if (directory->getChildCount() > 0)
    {
        return false;
    }

    VFSNode* parentNode = directory->getParent();
    if (parentNode == nullptr || !parentNode->isDirectory())
    {
        return false;
    }

    Directory* parentDir = static_cast<Directory*>(parentNode);
    if (parentDir->removeChild(directory->getName()))
    {
        delete directory;
        return true;
    }

    return false;
}

bool VFS::createFile(const std::string& name)
{
    if (name.empty() || name == "." || name == "..")
    {
        return false;
    }

    Directory* parentDir = currentDirectory;
    std::string fileName = name;

    size_t lastSlash = name.find_last_of('/');
    if (lastSlash != std::string::npos)
    {
        std::string parentPath = name.substr(0, lastSlash);
        fileName = name.substr(lastSlash + 1);

        if (parentPath.empty()) parentDir = root;
        else parentDir = resolveDirectory(parentPath);

        if (parentDir == nullptr || fileName.empty() || fileName == "." || fileName == "..")
        {
            return false;
        }
    }

    if (parentDir->hasChild(fileName))
    {
        return false; // File or directory with this name already exists
    }

    File* file = new File(fileName, parentDir);
    if (!parentDir->addChild(file))
    {
        delete file;
        return false;
    }

    return true;
}

bool VFS::removeFile(const std::string& name)
{
    if (name.empty())
    {
        return false;
    }

    VFSNode* node = resolvePath(name);
    if (node == nullptr || !node->isFile())
    {
        return false;
    }

    File* file = static_cast<File*>(node);
    VFSNode* parentNode = file->getParent();
    if (parentNode == nullptr || !parentNode->isDirectory())
    {
        return false;
    }

    Directory* parentDir = static_cast<Directory*>(parentNode);
    if (parentDir->removeChild(file->getName()))
    {
        delete file;
        return true;
    }

    return false;
}

bool VFS::removeNode(const std::string& name)
{
    VFSNode* node = resolvePath(name);
    if (node == nullptr)
    {
        return false;
    }

    if (node->isFile())
    {
        return removeFile(name);
    }
    else if (node->isDirectory())
    {
        return removeDirectory(name);
    }

    return false;
}

VFSNode* VFS::find(const std::string& path) const
{
    return resolvePath(path);
}

bool VFS::changeDirectory(const std::string& path)
{
    if (path.empty() || path == "~")
    {
        currentDirectory = root;
        return true;
    }

    Directory* directory = resolveDirectory(path);
    if (directory == nullptr)
    {
        return false;
    }

    currentDirectory = directory;
    return true;
}

void VFS::listDirectory(const std::string& path) const
{
    Directory* targetDir = currentDirectory;
    if (!path.empty())
    {
        targetDir = resolveDirectory(path);
        if (targetDir == nullptr)
        {
            std::cout << "[Error] Cannot access '" << path << "': No such directory.\n\n";
            return;
        }
    }

    const auto& children = targetDir->getChildren();
    if (children.empty())
    {
        std::cout << "  (empty directory)\n\n";
        return;
    }

    std::cout << std::left
              << std::setw(10) << "Type"
              << std::setw(14) << "Size"
              << "Name\n";
    std::cout << "---------------------------------------------\n";

    for (const VFSNode* node : children)
    {
        if (node == nullptr) continue;

        if (node->isDirectory())
        {
            const Directory* dir = static_cast<const Directory*>(node);
            std::string itemsStr = std::to_string(dir->getChildCount()) + " items";
            std::cout << std::left
                      << std::setw(10) << "[DIR]"
                      << std::setw(14) << itemsStr
                      << node->getName() << "/\n";
        }
        else
        {
            const File* file = static_cast<const File*>(node);
            std::string sizeStr = std::to_string(file->getSize()) + " B";
            std::cout << std::left
                      << std::setw(10) << "[FILE]"
                      << std::setw(14) << sizeStr
                      << node->getName() << "\n";
        }
    }
    std::cout << "---------------------------------------------\n";
    std::cout << "Total: " << children.size() << " node(s)\n\n";
}

void VFS::printTreeRecursive(const Directory* dir, const std::string& prefix) const
{
    if (dir == nullptr) return;

    const auto& children = dir->getChildren();
    for (size_t i = 0; i < children.size(); ++i)
    {
        bool isLast = (i + 1 == children.size());
        const VFSNode* child = children[i];
        if (child == nullptr) continue;

        std::string branch = isLast ? "└── " : "├── ";
        std::cout << prefix << branch << child->getName();

        if (child->isDirectory())
        {
            std::cout << "/\n";
            std::string nextPrefix = prefix + (isLast ? "    " : "│   ");
            printTreeRecursive(static_cast<const Directory*>(child), nextPrefix);
        }
        else
        {
            const File* file = static_cast<const File*>(child);
            std::cout << " (" << file->getSize() << " B)\n";
        }
    }
}

void VFS::printTree() const
{
    std::cout << "/\n";
    printTreeRecursive(root, "");
    std::cout << "\n";
}

bool VFS::writeFile(const std::string& path, const std::string& content)
{
    VFSNode* node = resolvePath(path);
    if (node == nullptr)
    {
        // If file doesn't exist, create it first
        if (!createFile(path))
        {
            return false;
        }
        node = resolvePath(path);
    }

    if (node == nullptr || !node->isFile())
    {
        return false;
    }

    File* file = static_cast<File*>(node);
    file->write(content);
    return true;
}

bool VFS::appendFile(const std::string& path, const std::string& content)
{
    VFSNode* node = resolvePath(path);
    if (node == nullptr)
    {
        // If file doesn't exist, create it first
        if (!createFile(path))
        {
            return false;
        }
        node = resolvePath(path);
    }

    if (node == nullptr || !node->isFile())
    {
        return false;
    }

    File* file = static_cast<File*>(node);
    file->append(content);
    return true;
}

bool VFS::readFile(const std::string& path) const
{
    VFSNode* node = resolvePath(path);
    if (node == nullptr || !node->isFile())
    {
        return false;
    }

    const File* file = static_cast<const File*>(node);
    std::cout << file->read() << "\n";
    return true;
}

std::string VFS::getCurrentPath() const
{
    if (currentDirectory == root)
    {
        return "/";
    }

    std::vector<std::string> parts;
    VFSNode* current = currentDirectory;

    while (current != nullptr && current != root)
    {
        parts.push_back(current->getName());
        current = current->getParent();
    }

    std::string path;
    for (auto it = parts.rbegin(); it != parts.rend(); ++it)
    {
        path += "/" + *it;
    }

    return path.empty() ? "/" : path;
}

Directory* VFS::getCurrentDirectory() const
{
    return currentDirectory;
}

Directory* VFS::getRoot() const
{
    return root;
}