#include <iostream>
#include <cassert>
#include "../src/vfs/vfs.h"

void printPass(const std::string& testName) {
    std::cout << "[PASS] " << testName << "\n";
}

void test_vfs_initial_state() {
    VFS vfs;
    assert(vfs.getRoot() != nullptr);
    assert(vfs.getCurrentDirectory() == vfs.getRoot());
    assert(vfs.getCurrentPath() == "/");
    printPass("Test 1: Initial VFS State & Root Directory");
}

void test_vfs_mkdir_and_cd() {
    VFS vfs;
    assert(vfs.createDirectory("home") == true);
    assert(vfs.createDirectory("home") == false); // Duplicate rejected
    assert(vfs.createDirectory("etc") == true);

    // Change directory
    assert(vfs.changeDirectory("home") == true);
    assert(vfs.getCurrentPath() == "/home");

    // Nested directory
    assert(vfs.createDirectory("user") == true);
    assert(vfs.changeDirectory("user") == true);
    assert(vfs.getCurrentPath() == "/home/user");

    // Parent navigation
    assert(vfs.changeDirectory("..") == true);
    assert(vfs.getCurrentPath() == "/home");

    assert(vfs.changeDirectory("..") == true);
    assert(vfs.getCurrentPath() == "/");

    // Absolute navigation
    assert(vfs.changeDirectory("/home/user") == true);
    assert(vfs.getCurrentPath() == "/home/user");

    // Invalid navigation
    assert(vfs.changeDirectory("non_existent") == false);
    assert(vfs.getCurrentPath() == "/home/user");

    printPass("Test 2: Directory Creation, Duplication Rejection & Navigation (cd, .., /)");
}

void test_vfs_file_io() {
    VFS vfs;
    assert(vfs.createFile("test.txt") == true);
    assert(vfs.createFile("test.txt") == false); // Duplicate rejected

    // Write content
    assert(vfs.writeFile("test.txt", "Hello MiniKERNAL!") == true);
    VFSNode* node = vfs.find("test.txt");
    assert(node != nullptr && node->isFile());
    File* file = static_cast<File*>(node);
    assert(file->read() == "Hello MiniKERNAL!");
    assert(file->getSize() == 17);

    // Append content
    assert(vfs.appendFile("test.txt", " Version 2 VFS.") == true);
    assert(file->read() == "Hello MiniKERNAL! Version 2 VFS.");
    assert(file->getSize() == 32);

    printPass("Test 3: File Creation, Overwrite, Append, and Size Tracking");
}

void test_vfs_removal() {
    VFS vfs;
    vfs.createDirectory("docs");
    vfs.changeDirectory("docs");
    vfs.createFile("manual.pdf");
    vfs.writeFile("manual.pdf", "PDF Data");
    vfs.changeDirectory("..");

    // Cannot remove non-empty directory
    assert(vfs.removeDirectory("docs") == false);

    // Remove file inside docs
    assert(vfs.removeFile("docs/manual.pdf") == true);
    assert(vfs.find("docs/manual.pdf") == nullptr);

    // Now removing empty directory succeeds
    assert(vfs.removeDirectory("docs") == true);
    assert(vfs.find("docs") == nullptr);

    printPass("Test 4: Deletion Safety (Protected Non-Empty Dirs & File Deletion)");
}

int main() {
    std::cout << "\n====================================================\n";
    std::cout << "         MiniKERNAL V2 VFS Unit Tests               \n";
    std::cout << "====================================================\n\n";

    test_vfs_initial_state();
    test_vfs_mkdir_and_cd();
    test_vfs_file_io();
    test_vfs_removal();

    std::cout << "\n>>> ALL VFS TESTS PASSED! <<<\n\n";
    return 0;
}
