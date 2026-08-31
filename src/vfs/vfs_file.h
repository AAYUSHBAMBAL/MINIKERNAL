#ifndef VFS_FILE_H
#define VFS_FILE_H

#include "vfs_node.h"
#include <string>

class File : public VFSNode
{
private:
    std::string content;

public:
    File(
        const std::string& fileName,
        VFSNode* parentNode = nullptr
    );

    // Write complete content to the file (overwrites existing content)
    void write(const std::string& data);

    // Append data to existing content
    void append(const std::string& data);

    // Read file content
    const std::string& read() const;

    // Clear file content
    void clear();

    // Return file size in bytes
    int getSize() const;
};

#endif // VFS_FILE_H