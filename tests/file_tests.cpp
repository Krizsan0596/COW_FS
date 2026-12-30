#include "File.hpp"
#include "gtest_lite.h"

int main() {
    TEST(FileTest, BasicIO) {
        File file("test.txt", "Content");
        EXPECT_EQ("test.txt", file.getName());
        EXPECT_EQ("Content", file.read());

        file.write("New content");
        EXPECT_EQ("New content", file.read());
    } END

    TEST(FileTest, CopyBehavior) {
        File original("original.txt", "Content");
        File copy(original);

        EXPECT_EQ(original.read(), copy.read());

        copy.write("New content");

        EXPECT_EQ("Content", original.read());
        EXPECT_EQ("New content", copy.read());
    } END

    return gtest_lite::test.fail() ? 1 : 0;
}
