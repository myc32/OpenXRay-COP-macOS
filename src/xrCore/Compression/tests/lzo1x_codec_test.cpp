#include "../lzo1x_decoder.h"
#include "../lzo1x_encoder.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <random>
#include <string>
#include <vector>

#ifdef LZO_TEST_ORACLE
#include <lzo/lzo1x.h>
#endif

namespace
{
using Bytes = std::vector<std::uint8_t>;

void check(bool condition, const char* message)
{
    if (!condition)
    {
        std::cerr << message << '\n';
        std::exit(1);
    }
}

void round_trip(const Bytes& input, const Bytes& dictionary)
{
    StalkerDB::Lzo1xEncoder encoder;
    StalkerDB::Lzo1xDecoder decoder;
    const std::uint8_t* dict = dictionary.empty() ? nullptr : dictionary.data();
    Bytes compressed;
    Bytes decoded;
    std::string error;
    const std::size_t bound = input.size() + input.size() / 64 + 19;

    check(encoder.encode(input.data(), input.size(), compressed, bound, dict, dictionary.size(), error, true),
        "High-compression encoding failed or exceeded LZO bound");
    if (!decoder.decode(compressed.data(), compressed.size(), decoded, input.size() + 10, false,
            dict, dictionary.size(), error) || decoded != input)
    {
        std::cerr << "Variable-size round trip failed: input=" << input.size()
                  << " dictionary=" << dictionary.size() << " compressed=" << compressed.size()
                  << " decoded=" << decoded.size() << " error=" << error << '\n';
        std::exit(1);
    }
    check(decoder.decode(compressed.data(), compressed.size(), decoded, input.size(), true,
              dict, dictionary.size(), error) && decoded == input,
        "Exact-size round trip failed");
    if (!input.empty())
    {
        check(!decoder.decode(compressed.data(), compressed.size(), decoded, input.size() - 1, false,
                  dict, dictionary.size(), error), "Undersized output accepted");
        check(!decoder.decode(compressed.data(), compressed.size(), decoded, input.size() + 1, true,
                  dict, dictionary.size(), error), "Incorrect exact output size accepted");
    }
    check(!decoder.decode(compressed.data(), compressed.size() - 1, decoded, input.size(), true,
              dict, dictionary.size(), error), "Truncated input accepted");

#ifdef LZO_TEST_ORACLE
    Bytes oracle_output(input.size() + 16);
    lzo_uint oracle_size = oracle_output.size();
    const int result = dictionary.empty()
        ? lzo1x_decompress_safe(compressed.data(), compressed.size(), oracle_output.data(), &oracle_size, nullptr)
        : lzo1x_decompress_dict_safe(compressed.data(), compressed.size(), oracle_output.data(), &oracle_size,
              nullptr, dictionary.data(), dictionary.size());
    check(result == LZO_E_OK && oracle_size == input.size() &&
              std::equal(input.begin(), input.end(), oracle_output.begin()),
        "Reference decoder rejected our output");

    std::vector<std::max_align_t> work((LZO1X_999_MEM_COMPRESS + sizeof(std::max_align_t) - 1) /
        sizeof(std::max_align_t));
    Bytes oracle_compressed(bound);
    oracle_size = oracle_compressed.size();
    const int compressed_result = dictionary.empty()
        ? lzo1x_999_compress(input.data(), input.size(), oracle_compressed.data(), &oracle_size, work.data())
        : lzo1x_999_compress_dict(input.data(), input.size(), oracle_compressed.data(), &oracle_size, work.data(),
              dictionary.data(), dictionary.size());
    check(compressed_result == LZO_E_OK, "Reference encoder failed");
    check(decoder.decode(oracle_compressed.data(), oracle_size, decoded, input.size() + 10, false,
              dict, dictionary.size(), error) && decoded == input,
        "Our decoder rejected reference output");
    if (dictionary.empty())
    {
        oracle_size = oracle_compressed.size();
        check(lzo1x_1_compress(input.data(), input.size(), oracle_compressed.data(), &oracle_size, work.data()) ==
                  LZO_E_OK, "Reference fast encoder failed");
        check(decoder.decode(oracle_compressed.data(), oracle_size, decoded, input.size() + 10, false,
                  nullptr, 0, error) && decoded == input, "Our decoder rejected reference fast output");
    }
#endif
    check(encoder.encode(input.data(), input.size(), compressed, bound, dict, dictionary.size(), error),
        "Fast encoding failed or exceeded LZO bound");
    check(decoder.decode(compressed.data(), compressed.size(), decoded, input.size(), true,
              dict, dictionary.size(), error) && decoded == input,
        "Fast round trip failed");
#ifdef LZO_TEST_ORACLE
    oracle_size = oracle_output.size();
    const int fast_result = dictionary.empty()
        ? lzo1x_decompress_safe(compressed.data(), compressed.size(), oracle_output.data(), &oracle_size, nullptr)
        : lzo1x_decompress_dict_safe(compressed.data(), compressed.size(), oracle_output.data(), &oracle_size,
              nullptr, dictionary.data(), dictionary.size());
    check(fast_result == LZO_E_OK && oracle_size == input.size() &&
              std::equal(input.begin(), input.end(), oracle_output.begin()),
        "Reference decoder rejected our fast output");
#endif
}
}

int main(int argc, char** argv)
{
#ifdef LZO_TEST_ORACLE
    check(lzo_init() == LZO_E_OK, "Reference LZO initialization failed");
#endif
    std::mt19937 random(0x584c5a4f);
    Bytes dictionary(50000);
    for (auto& byte : dictionary)
        byte = static_cast<std::uint8_t>(random());

    for (std::size_t size : {0U, 1U, 2U, 3U, 4U, 18U, 19U, 238U, 239U, 1024U, 16384U, 65536U})
    {
        Bytes input(size);
        for (auto& byte : input)
            byte = static_cast<std::uint8_t>(random());
        round_trip(input, {});
        round_trip(input, dictionary);
        for (std::size_t i = 0; i < size; ++i)
            input[i] = static_cast<std::uint8_t>(i % 7);
        round_trip(input, {});
        round_trip(input, dictionary);
    }

    Bytes input(dictionary.end() - 3000, dictionary.end());
    round_trip(input, dictionary);
    round_trip(Bytes{'a', 'b', 'c', 'a', 'b', 'c', 'a', 'b', 'c'},
        Bytes{'a', 'b', 'c'});
    for (std::size_t offset : {1U, 16383U, 16384U, 16385U, 32767U, 32768U, 49151U})
    {
        Bytes source(dictionary.end() - offset, dictionary.end() - offset + std::min<std::size_t>(offset, 1000));
        round_trip(source, dictionary);
    }
    for (unsigned iteration = 0; iteration < 400; ++iteration)
    {
        Bytes data(random() % 6000);
        for (std::size_t i = 0; i < data.size(); ++i)
        {
            if (i > 0 && (random() % 5) != 0)
                data[i] = data[random() % i];
            else
                data[i] = static_cast<std::uint8_t>(random());
        }
        round_trip(data, iteration % 2 ? dictionary : Bytes{});
    }
    StalkerDB::Lzo1xEncoder encoder;
    StalkerDB::Lzo1xDecoder decoder;
    Bytes compressed, decoded;
    std::string error;
    check(encoder.encode(input.data(), input.size(), compressed, input.size() + 64,
              dictionary.data(), dictionary.size(), error), "Dictionary encoding failed");
    check(compressed.size() < input.size() / 2, "Dictionary not used for repeated data");
    check(!decoder.decode(compressed.data(), compressed.size(), decoded, input.size(), true, nullptr, 0, error),
        "Dictionary stream decoded without its dictionary");
    check(!encoder.encode(input.data(), input.size(), compressed, 2, dictionary.data(), dictionary.size(), error),
        "Undersized compressed output accepted");
    const Bytes invalid = {0x21, 0, 0, 0x11, 0, 0};
    check(!decoder.decode(invalid.data(), invalid.size(), decoded, 100, false, nullptr, 0, error),
        "Invalid lookbehind accepted");
    const Bytes trailing = {0x11, 0, 0, 0};
    check(!decoder.decode(trailing.data(), trailing.size(), decoded, 0, false, nullptr, 0, error),
        "Trailing input accepted");
    const Bytes literal_stream = {22, 'h', 'e', 'l', 'l', 'o', 0x11, 0, 0};
    const Bytes hello = {'h', 'e', 'l', 'l', 'o'};
    check(decoder.decode(literal_stream.data(), literal_stream.size(), decoded, hello.size(), error) &&
              decoded == hello, "Known literal stream failed");
    for (unsigned iteration = 0; iteration < 10000; ++iteration)
    {
        Bytes malformed(random() % 100);
        for (auto& byte : malformed)
            byte = static_cast<std::uint8_t>(random());
        decoder.decode(malformed.data(), malformed.size(), decoded, 512, false,
            dictionary.data(), dictionary.size(), error);
    }
    for (int i = 1; i < argc; ++i)
    {
        std::ifstream file(argv[i], std::ios::binary);
        check(file.is_open(), "Cannot open codec test input");
        const Bytes data{std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};
        check(!file.bad(), "Cannot read codec test input");
        round_trip(data, {});
    }
    std::cout << "LZO1X codec tests passed\n";
}
