#include "stdafx.h"
#include "lzo_compressor.h"
#include "lzo1x_decoder.h"
#include "lzo1x_encoder.h"
#include <cstring>

int lzo_compress_dict(
    const void* input, u32 inputSize, void* output, u32& outputSize, void* workMem, const void* dict, u32 dictSize)
{
    (void)workMem;
    if (!output || (!input && inputSize))
    {
        Msg("! LZO compression failed: invalid buffer");
        outputSize = 0;
        return LZO_CODEC_ERROR;
    }
    StalkerDB::Lzo1xEncoder encoder;
    std::vector<std::uint8_t> compressed;
    std::string error;
    if (!encoder.encode(static_cast<const std::uint8_t*>(input), inputSize, compressed, outputSize,
            static_cast<const std::uint8_t*>(dict), dictSize, error, true))
    {
        Msg("! LZO compression failed: %s", error.c_str());
        outputSize = 0;
        return LZO_CODEC_ERROR;
    }
    if (!compressed.empty())
        std::memcpy(output, compressed.data(), compressed.size());
    outputSize = static_cast<u32>(compressed.size());
    return LZO_CODEC_OK;
}

int lzo_decompress_dict(
    const void* input, u32 inputSize, void* output, u32& outputSize, void* workMem, const void* dict, u32 dictSize)
{
    (void)workMem;
    if (!output)
    {
        Msg("! LZO decompression failed: invalid buffer");
        outputSize = 0;
        return LZO_CODEC_ERROR;
    }
    StalkerDB::Lzo1xDecoder decoder;
    std::vector<std::uint8_t> decoded;
    std::string error;
    if (!decoder.decode(static_cast<const std::uint8_t*>(input), inputSize, decoded, outputSize, false,
            static_cast<const std::uint8_t*>(dict), dictSize, error))
    {
        Msg("! LZO decompression failed: %s", error.c_str());
        outputSize = 0;
        return LZO_CODEC_ERROR;
    }
    if (!decoded.empty())
        std::memcpy(output, decoded.data(), decoded.size());
    outputSize = static_cast<u32>(decoded.size());
    return LZO_CODEC_OK;
}

int lzo_initialize() { return LZO_CODEC_OK; }
u32 lzo_get_workmem_size() { return 0; }
