#ifndef __BYTEORDER_H
#define __BYTEORDER_H

#include <cstdint>

namespace GNET
{
#if defined BYTE_ORDER_BIG_ENDIAN
    constexpr std::uint16_t byteorder_16(std::uint16_t x) { return x; }
    constexpr std::uint32_t byteorder_32(std::uint32_t x) { return x; }
    constexpr std::uint64_t byteorder_64(std::uint64_t x) { return x; }
#elif defined __GNUC__
    inline constexpr std::uint16_t byteorder_16(const std::uint16_t x) { return __builtin_bswap16(x); }
    inline constexpr std::uint32_t byteorder_32(const std::uint32_t x) { return __builtin_bswap32(x); }
    inline constexpr std::uint64_t byteorder_64(const std::uint64_t x) { return __builtin_bswap64(x); }
#elif defined WIN32
    inline constexpr std::uint16_t byteorder_16(const std::uint16_t x) { return _byteswap_ushort(x); }
    inline constexpr std::uint32_t byteorder_32(const std::uint32_t x) { return _byteswap_ulong(x); }
    inline constexpr std::uint64_t byteorder_64(const std::uint64_t x) { return _byteswap_uint64(x); }
#else
    #error "Unsupported platform"
#endif
}

#endif

