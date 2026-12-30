#include "Block.hpp"
#include "gtest_lite.h"

#include <cstddef>
#include <memory>
#include <string>

struct BlockChecksumTestAccess {
    static void corruptChecksum(Block& block) {
        block.checksum ^= 1U;
    }

    static void corruptData(Block& block, std::size_t offset) {
        block.data[offset] ^= 1;
    }
};

int main() {
    TEST(ChecksumTest, EmptyBlockHasValidChecksum) {
        const Block block("");
        EXPECT_EQ(std::string(BLOCK_SIZE, '\0'), block.read());
    } END

    TEST(ChecksumTest, ShortBlockHasValidChecksumIncludingPadding) {
        const std::string content = "Checksum test";
        std::string expected = content;
        expected.resize(BLOCK_SIZE, '\0');
        const Block block(content);

        EXPECT_EQ(expected, block.read());
        EXPECT_EQ(expected, block.read());
    } END

    TEST(ChecksumTest, FullBinaryBlockHasValidChecksum) {
        std::string content(BLOCK_SIZE, '\0');
        for (std::size_t i = 0; i < content.size(); ++i) {
            content[i] = static_cast<char>(i % 256);
        }
        const Block block(content);
        EXPECT_EQ(content, block.read());
    } END

    TEST(ChecksumTest, ChangedWriteHasValidChecksum) {
        const auto original = std::make_shared<Block>("Original data");
        std::string replacement(BLOCK_SIZE, 'R');
        const auto updated = original->write(replacement.data());

        EXPECT_NE(original, updated);
        EXPECT_EQ(replacement, updated->read());
        std::string expectedOriginal = "Original data";
        expectedOriginal.resize(BLOCK_SIZE, '\0');
        EXPECT_EQ(expectedOriginal, original->read());

        const auto shortened = updated->write("Short");
        std::string expectedShort = "Short";
        expectedShort.resize(BLOCK_SIZE, '\0');
        EXPECT_EQ(expectedShort, shortened->read());
    } END

    TEST(ChecksumTest, UnchangedWritePreservesValidChecksum) {
        const auto block = std::make_shared<Block>("Unchanged data");
        const auto unchanged = block->write("Unchanged data");
        EXPECT_EQ(block, unchanged);
        std::string expected = "Unchanged data";
        expected.resize(BLOCK_SIZE, '\0');
        EXPECT_EQ(expected, unchanged->read());
    } END

    TEST(ChecksumTest, IncorrectStoredChecksumIsRejected) {
        Block block("Intact data");
        BlockChecksumTestAccess::corruptChecksum(block);

        EXPECT_THROW((void)block.read(), const ChecksumError&);
        EXPECT_THROW((void)block.read(), const ChecksumError&);
    } END

    TEST(ChecksumTest, CorruptedDataIsRejectedAcrossBlock) {
        const std::size_t offsets[] = {0, BLOCK_SIZE / 2, BLOCK_SIZE - 1};
        for (const std::size_t offset : offsets) {
            Block block(std::string(BLOCK_SIZE, 'A'));
            BlockChecksumTestAccess::corruptData(block, offset);
            EXPECT_THROW((void)block.read(), const ChecksumError&);
        }
    } END

    TEST(ChecksumTest, CorruptedZeroPaddingIsRejected) {
        const std::string content = "Short data";
        const std::size_t offsets[] = {content.size(), BLOCK_SIZE - 1};
        for (const std::size_t offset : offsets) {
            Block block(content);
            BlockChecksumTestAccess::corruptData(block, offset);
            EXPECT_THROW((void)block.read(), const ChecksumError&);
        }
    } END

    return gtest_lite::test.fail() ? 1 : 0;
}
