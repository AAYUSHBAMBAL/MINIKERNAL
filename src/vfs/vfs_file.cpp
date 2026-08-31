#include "vfs_file.h"

File::File(
    const std::string& fileName,
    VFSNode* parentNode
)
    : VFSNode(
        fileName,
        VFSNodeType::FILE,
        parentNode
    ),
    content("")
{
}

void File::write(const std::string& data)
{
    content = data;
}

void File::append(const std::string& data)
{
    content += data;
}

const std::string& File::read() const
{
    return content;
}

void File::clear()
{
    content.clear();
}

int File::getSize() const
{
    return static_cast<int>(content.size());
}