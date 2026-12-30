#include "Inode.hpp"
#include "gtest_lite.h"

int main() {
    TEST(InodeTest, BasicReadWrite) {
        Inode inode("Hello, world!");
        EXPECT_EQ("Hello, world!", inode.read());

        inode.write("New data");
        EXPECT_EQ("New data", inode.read());

        std::string largeData(1000, 'A');
        inode.write(largeData);
        EXPECT_EQ(largeData, inode.read());
    } END

    return gtest_lite::test.fail() ? 1 : 0;
}
