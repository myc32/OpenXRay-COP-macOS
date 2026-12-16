#include "lzo1x_encoder.h"

#include <algorithm>
#include <limits>

namespace StalkerDB
{
bool Lzo1xEncoder::encode(const std::uint8_t* input, std::size_t input_size,
    std::vector<std::uint8_t>& output, std::size_t output_capacity,
    const std::uint8_t* dictionary, std::size_t dictionary_size,
    std::string& error, bool high_compression) const
{
    output.clear();
    error.clear();

    if ((!input && input_size) || (!dictionary && dictionary_size))
    {
        error = "Invalid LZO input or dictionary";
        return false;
    }

    constexpr std::size_t max_distance = 0xbfff;
    constexpr std::size_t hash_size = 1 << 16;
    constexpr std::size_t no_position = std::numeric_limits<std::size_t>::max();
    if (dictionary_size > max_distance)
    {
        dictionary += dictionary_size - max_distance;
        dictionary_size = max_distance;
    }
    if (input_size > no_position - dictionary_size)
    {
        error = "LZO input too large";
        return false;
    }

    const std::size_t end = dictionary_size + input_size;
    std::vector<std::size_t> positions(hash_size, no_position);
    std::vector<std::size_t> previous(high_compression ? max_distance + 1 : 0, no_position);
    auto byte_at = [&](std::size_t position) -> std::uint8_t
    {
        return position < dictionary_size ? dictionary[position] : input[position - dictionary_size];
    };
    auto hash_at = [&](std::size_t position) -> std::size_t
    {
        const std::uint32_t value = (std::uint32_t(byte_at(position)) << 16) |
            (std::uint32_t(byte_at(position + 1)) << 8) | byte_at(position + 2);
        return (value * 0x1e35a7bdU) >> 16;
    };
    auto remember = [&](std::size_t position) -> std::size_t
    {
        const std::size_t hash = hash_at(position);
        const std::size_t candidate = positions[hash];
        if (high_compression)
            previous[position % previous.size()] = candidate;
        positions[hash] = position;
        return candidate;
    };
    auto append = [&](std::uint8_t value) -> bool
    {
        if (output.size() == output_capacity)
            return false;
        output.push_back(value);
        return true;
    };
    auto append_length = [&](std::size_t value) -> bool
    {
        while (value > 255)
        {
            if (!append(0))
                return false;
            value -= 255;
        }
        return append(static_cast<std::uint8_t>(value));
    };
    std::size_t previous_offset_byte = no_position;
    auto literals = [&](std::size_t start, std::size_t count) -> bool
    {
        if (previous_offset_byte == no_position)
        {
            if (count && count <= 238)
            {
                if (!append(static_cast<std::uint8_t>(count + 17)))
                    return false;
            }
            else if (count)
            {
                if (!append(0) || !append_length(count - 18))
                    return false;
            }
        }
        else if (count <= 3)
        {
            output[previous_offset_byte] |= static_cast<std::uint8_t>(count);
        }
        else if (count <= 18)
        {
            if (!append(static_cast<std::uint8_t>(count - 3)))
                return false;
        }
        else if (!append(0) || !append_length(count - 18))
            return false;

        if (count > output_capacity - output.size())
            return false;
        if (count)
            output.insert(output.end(), input + start, input + start + count);
        return true;
    };
    auto match = [&](std::size_t distance, std::size_t length) -> bool
    {
        std::size_t encoded;
        if (distance <= 0x4000)
        {
            if (length <= 33)
            {
                if (!append(static_cast<std::uint8_t>(0x20 | (length - 2))))
                    return false;
            }
            else if (!append(0x20) || !append_length(length - 33))
                return false;
            encoded = (distance - 1) << 2;
        }
        else
        {
            const std::size_t offset = distance - 0x4000;
            const std::uint8_t high = static_cast<std::uint8_t>((offset & 0x4000) >> 11);
            if (length <= 9)
            {
                if (!append(static_cast<std::uint8_t>(0x10 | high | (length - 2))))
                    return false;
            }
            else if (!append(static_cast<std::uint8_t>(0x10 | high)) || !append_length(length - 9))
                return false;
            encoded = (offset & 0x3fff) << 2;
        }
        previous_offset_byte = output.size();
        return append(static_cast<std::uint8_t>(encoded)) &&
            append(static_cast<std::uint8_t>(encoded >> 8));
    };

    for (std::size_t i = 0; i < dictionary_size && end - i >= 3; ++i)
        remember(i);

    std::size_t position = dictionary_size;
    std::size_t literal_start = 0;
    while (end - position >= 4)
    {
        std::size_t candidate = remember(position);
        if (position == dictionary_size)
        {
            ++position;
            continue;
        }
        std::size_t length = 0;
        std::size_t best_candidate = no_position;
        unsigned attempts = 0;
        while (candidate != no_position && position - candidate <= max_distance)
        {
            std::size_t candidate_length = 0;
            while (candidate_length < end - position &&
                byte_at(candidate + candidate_length) == byte_at(position + candidate_length))
                ++candidate_length;
            if (candidate_length > length)
            {
                length = candidate_length;
                best_candidate = candidate;
            }
            if (!high_compression || length == end - position || ++attempts == 64)
                break;
            candidate = previous[candidate % previous.size()];
        }
        if (length < 4)
        {
            ++position;
            continue;
        }
        if (!literals(literal_start, position - dictionary_size - literal_start) ||
            !match(position - best_candidate, length))
        {
            error = "LZO output capacity exceeded";
            output.clear();
            return false;
        }
        const std::size_t next = position + length;
        for (++position; position < next && end - position >= 3; ++position)
            remember(position);
        position = next;
        literal_start = position - dictionary_size;
    }

    if (!literals(literal_start, input_size - literal_start) ||
        !append(0x11) || !append(0) || !append(0))
    {
        error = "LZO output capacity exceeded";
        output.clear();
        return false;
    }
    return true;
}
}
