#pragma once

#include "Exceptions.hpp"

#include <cstdint>
#include <memory>
#include <string>

#define BLOCK_SIZE 512

class Block : public std::enable_shared_from_this<Block>{
    friend struct BlockChecksumTestAccess;

private:
    char data[BLOCK_SIZE];
    uint32_t checksum;

public:
    Block() = delete;
    explicit Block(const std::string& Data);
    [[nodiscard]] std::string read() const;
    [[nodiscard]] std::shared_ptr<Block> write(const char newData[BLOCK_SIZE]);
};
