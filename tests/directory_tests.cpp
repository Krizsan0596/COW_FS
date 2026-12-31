#include "Directory.hpp"
#include "File.hpp"
#include "Symlink.hpp"
#include "gtest_lite.h"

int main() {
    TEST(DirectoryTest, BasicOperations) {
        Directory dir("root");
        dir.mkdir("subdir");

        std::shared_ptr<FSObject> obj = dir.get("subdir");
        EXPECT_EQ("subdir", obj->getName());
        EXPECT_NE(nullptr, dynamic_cast<Directory*>(obj.get()));

        EXPECT_THROW((void)dir.get("nonexistent"), std::runtime_error&);
    } END

    TEST(DirectoryTest, RecursiveCopy) {
        Directory root("root");
        root.mkdir("subdir");
        std::shared_ptr<File> file = root.touch("file.txt");
        root.ln("link", file);

        Directory copy = root;
        EXPECT_EQ("subdir", copy.get("subdir")->getName());
        EXPECT_EQ("link", copy.get("link")->getName());

        auto link = dynamic_cast<Symlink*>(copy.get("link").get());
        EXPECT_NE(nullptr, link);
        EXPECT_EQ(copy.get("file.txt"), link->resolve());

        copy.mkdir("newdir");
        EXPECT_THROW((void)root.get("newdir"), std::runtime_error&);
        EXPECT_NE(nullptr, copy.get("newdir"));
    } END

    TEST(DirectoryTest, RemoveAndRegrow) {
        Directory dir("root", 12);
        auto file = dir.touch("kept");
        dir.ln("link", file);
        for (int i = 0; i < 10; ++i) {
            dir.mkdir("dir" + std::to_string(i));
        }

        for (int i = 0; i < 10; ++i) {
            dir.removeDir("dir" + std::to_string(i));
            EXPECT_EQ(file, dir.get("kept"));
            EXPECT_EQ(file, dir.get("link")->resolve());
        }
        dir.removeFile("kept");
        EXPECT_EQ(file, dir.get("link")->resolve());
        dir.removeFile("link");
        EXPECT_THROW((void)dir.get("kept"), std::runtime_error&);
        EXPECT_THROW((void)dir.get("link"), std::runtime_error&);

        for (int i = 0; i < 20; ++i) {
            (void)dir.touch("file" + std::to_string(i));
        }
        for (int i = 0; i < 20; ++i) {
            dir.removeFile("file" + std::to_string(i));
        }
        dir.mkdir("regrown");
        EXPECT_NE(nullptr, dir.get("regrown"));
    } END

    TEST(DirectoryTest, ShrinkSmallCapacities) {
        for (size_t capacity = 0; capacity <= 3; ++capacity) {
            Directory dir("root", capacity);
            for (int i = 0; i < 3; ++i) {
                (void)dir.touch("file");
                dir.removeFile("file");
                dir.mkdir("subdir");
                dir.removeDir("subdir");
            }
            (void)dir.touch("kept");
            Directory copy(dir);
            EXPECT_EQ("kept", copy.get("kept")->getName());
        }
    } END

    return gtest_lite::test.fail() ? 1 : 0;
}
