#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace StalkerDB
{

class Lzo1xDecoder
{
public:
    bool decode(
        const std::uint8_t* input,
        std::size_t input_size,
        std::vector<std::uint8_t>& output,
        std::size_t expected_output_size,
        std::string& error
    ) const;

    bool decode(
        const std::uint8_t* input,
        std::size_t input_size,
        std::vector<std::uint8_t>& output,
        std::size_t output_capacity,
        bool require_exact_size,
        const std::uint8_t* dictionary,
        std::size_t dictionary_size,
        std::string& error
    ) const;
};

}
