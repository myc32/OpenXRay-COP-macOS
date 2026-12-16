#include "lzo1x_decoder.h"

#include <algorithm>
#include <limits>

namespace StalkerDB
{
bool Lzo1xDecoder::decode(
    const std::uint8_t* input,
    std::size_t input_size,
    std::vector<std::uint8_t>& output,
    std::size_t expected_output_size,
    std::string& error
) const
{
    return decode(input, input_size, output, expected_output_size, true, nullptr, 0, error);
}

bool Lzo1xDecoder::decode(
    const std::uint8_t* input,
    std::size_t input_size,
    std::vector<std::uint8_t>& output,
    std::size_t expected_output_size,
    bool require_exact_size,
    const std::uint8_t* dictionary,
    std::size_t dictionary_size,
    std::string& error
) const
{
    output.clear();
    error.clear();

    auto fail = [&](const char* message,
                    std::size_t position) -> bool
    {
        output.resize(position);
        error = message;
        error += " output_pos=" + std::to_string(position);
        return false;
    };

    if (!input || input_size < 3)
        return fail("Invalid LZO input", 0);

    if (!dictionary && dictionary_size != 0)
        return fail("Invalid LZO dictionary", 0);

    if (expected_output_size > output.max_size())
        return fail("Expected output size too large", 0);

    output.resize(expected_output_size);

    std::size_t ip = 0;
    std::size_t op = 0;
    std::size_t state = 0;

    auto read_byte = [&](std::uint8_t& value) -> bool
    {
        if (ip >= input_size)
            return false;
        value = input[ip++];
        return true;
    };

    auto copy_literals = [&](std::size_t count) -> bool
    {
        if (count > input_size - ip ||
            count > expected_output_size - op)
            return false;

        if (count != 0)
            std::copy_n(input + ip, count, output.data() + op);
        ip += count;
        op += count;
        return true;
    };

    auto copy_match = [&](std::size_t distance,
                          std::size_t count) -> bool
    {
        if (distance == 0 || (distance > op && distance - op > dictionary_size) ||
            count > expected_output_size - op)
            return false;

        for (std::size_t i = 0; i < count; ++i)
        {
            if (distance > op)
                output[op] = dictionary[dictionary_size - (distance - op)];
            else
                output[op] = output[op - distance];
            ++op;
        }

        return true;
    };

    auto read_extended_length = [&](std::size_t base,
                                    std::size_t& length) -> bool
    {
        length = base;
        std::uint8_t value = 0;

        do
        {
            if (!read_byte(value))
                return false;

            if (value == 0)
            {
                if (length >
                    std::numeric_limits<std::size_t>::max() - 255)
                    return false;
                length += 255;
            }
        }
        while (value == 0);

        if (length >
            std::numeric_limits<std::size_t>::max() - value)
            return false;

        length += value;
        return true;
    };

    // Initial literal sequence.
    if (input[ip] >= 22)
    {
        const std::size_t length = input[ip++] - 17;

        if (!copy_literals(length))
            return fail("Invalid initial literal run", op);

        state = 4;
    }
    else if (input[ip] >= 18)
    {
        state = input[ip++] - 17;

        if (!copy_literals(state))
            return fail("Invalid initial short literal run", op);
    }

    while (true)
    {
        std::uint8_t inst = 0;

        if (!read_byte(inst))
            return fail("Unexpected end of input", op);

        std::size_t length = 0;
        std::size_t distance = 0;
        std::size_t next_state = 0;

        // M2: opcodes 64..255.
        if (inst & 0xC0)
        {
            std::uint8_t high = 0;

            if (!read_byte(high))
                return fail("Truncated M2", op);

            distance =
                (static_cast<std::size_t>(high) << 3) +
                ((inst >> 2) & 7) + 1;

            length = (inst >> 5) + 1;
            next_state = inst & 3;
        }
        // M3: opcodes 32..63.
        else if (inst & 0x20)
        {
            length = (inst & 0x1F) + 2;

            if (length == 2)
            {
                std::size_t extra = 0;

                if (!read_extended_length(31, extra))
                    return fail("Invalid M3 length", op);

                if (extra > std::numeric_limits<std::size_t>::max() - 2)
                    return fail("Invalid M3 length", op);
                length = 2 + extra;
            }

            if (input_size - ip < 2)
                return fail("Truncated M3", op);

            const std::size_t encoded =
                static_cast<std::size_t>(input[ip]) |
                (static_cast<std::size_t>(input[ip + 1]) << 8);

            ip += 2;

            distance = (encoded >> 2) + 1;
            next_state = encoded & 3;
        }
        // M4: opcodes 16..31.
        else if (inst & 0x10)
        {
            length = (inst & 7) + 2;

            if (length == 2)
            {
                std::size_t extra = 0;

                if (!read_extended_length(7, extra))
                    return fail("Invalid M4 length", op);

                if (extra > std::numeric_limits<std::size_t>::max() - 2)
                    return fail("Invalid M4 length", op);
                length = 2 + extra;
            }

            if (input_size - ip < 2)
                return fail("Truncated M4", op);

            const std::size_t encoded =
                static_cast<std::size_t>(input[ip]) |
                (static_cast<std::size_t>(input[ip + 1]) << 8);

            ip += 2;

            const std::size_t offset =
                (static_cast<std::size_t>(inst & 8) << 11) +
                (encoded >> 2);

            next_state = encoded & 3;

            // M4 end marker.
            if (offset == 0)
            {
                if (require_exact_size && op != expected_output_size)
                    return fail("Decoded output size mismatch", op);

                if (ip != input_size)
                    return fail("Trailing data after end marker", op);

                output.resize(op);
                return true;
            }

            distance = 0x4000 + offset;
        }
        else
        {
            // M1 or long literal run, depending on previous state.
            if (state == 0)
            {
                length = inst + 3;

                if (length == 3)
                {
                    std::size_t extra = 0;
                    if (!read_extended_length(15, extra))
                        return fail("Invalid literal length", op);
                    if (extra > std::numeric_limits<std::size_t>::max() - 3)
                        return fail("Invalid literal length", op);
                    length = 3 + extra;
                }

                if (!copy_literals(length))
                    return fail("Invalid long literal run", op);

                state = 4;
                continue;
            }

            std::uint8_t high = 0;

            if (!read_byte(high))
                return fail("Truncated M1", op);

            next_state = inst & 3;

            if (state != 4)
            {
                distance =
                    (inst >> 2) +
                    (static_cast<std::size_t>(high) << 2) + 1;

                length = 2;
            }
            else
            {
                distance =
                    (inst >> 2) +
                    (static_cast<std::size_t>(high) << 2) + 2049;

                length = 3;
            }
        }

        if (!copy_match(distance, length))
            return fail("Invalid match or lookbehind", op);

        state = next_state;

        if (!copy_literals(state))
            return fail("Invalid trailing literals", op);
    }
}
} // namespace StalkerDB
