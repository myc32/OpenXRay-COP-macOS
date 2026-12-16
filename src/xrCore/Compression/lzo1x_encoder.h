#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace StalkerDB
{
class Lzo1xEncoder
{
public:
    bool encode(const std::uint8_t* input, std::size_t input_size,
        std::vector<std::uint8_t>& output, std::size_t output_capacity,
        const std::uint8_t* dictionary, std::size_t dictionary_size,
        std::string& error, bool high_compression = false) const;
};
}
