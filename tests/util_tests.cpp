#include "Util.hpp"
#include "gtest_lite.h"

int main() {
    TEST(UtilTest, ChecksumError) {
        const ChecksumError error("Block checksum mismatch");
        const std::runtime_error& base = error;
        EXPECT_EQ(std::string("Block checksum mismatch"), std::string(base.what()));
    } END

    TEST(UtilTest, GrowByHalf) {
        EXPECT_EQ(8U, growByHalf(0));
        EXPECT_EQ(12U, growByHalf(8));
        EXPECT_EQ(2U, growByHalf(1));
        EXPECT_EQ(3U, growByHalf(2));
    } END

    TEST(UtilTest, ResizeArray) {
        auto arr = std::make_unique<int[]>(2);
        arr[0] = 10;
        arr[1] = 20;

        auto arr2 = resizeArray(std::move(arr), 2, 5);
        EXPECT_EQ(10, arr2[0]);
        EXPECT_EQ(20, arr2[1]);

        auto arr3 = resizeArray(std::move(arr2), 2, 0);
        EXPECT_EQ(nullptr, arr3.get());
    } END

    return gtest_lite::test.fail() ? 1 : 0;
}
