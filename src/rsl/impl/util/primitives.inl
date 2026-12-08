#pragma once

RYTHE_MSVC_SUPPRESS_WARNING_WITH_PUSH(5046)
#include <cstddef>
#include <cstdint>
RYTHE_MSVC_SUPPRESS_WARNING_POP

namespace rsl
{
    using uint8 = std::uint8_t;
    using uint16 = std::uint16_t;
    using uint32 = std::uint32_t;
    using uint64 = std::uint64_t;

    using int8 = std::int8_t;
    using int16 = std::int16_t;
    using int32 = std::int32_t;
    using int64 = std::int64_t;

    using uint_max = std::uintmax_t;
    using int_max = std::intmax_t;

    using size_type = std::size_t;

    inline namespace literals
    {
        constexpr size_type operator""_k(const size_type value) noexcept
        {
            return value * 1000ull;
        }

        constexpr size_type operator""_m(const size_type value) noexcept
        {
            return value * 1000000ull;
        }

        constexpr size_type operator""_g(const size_type value) noexcept
        {
            return value * 1000000000ull;
        }

        constexpr size_type operator ""_kb(const size_type value) noexcept
        {
            return value << 10u;
        }

        constexpr size_type operator ""_mb(const size_type value) noexcept
        {
            return value << 20u;
        }

        constexpr size_type operator ""_gb(const size_type value) noexcept
        {
            return value << 30u;
        }
    }

    using index_type = std::size_t;
    using diff_type = std::ptrdiff_t;
    using ptr_type = std::uintptr_t;
    using nullptr_type = std::nullptr_t;

    using float32 = float;
    using float64 = double;
    // long double does not have good enough support on all compilers and platforms
    using float_max = long double;

    using u8 = uint8_t;
    using u16 = uint16_t;
    using u32 = uint32_t;
    using u64 = uint64_t;

    using i8 = int8_t;
    using i16 = int16_t;
    using i32 = int32_t;
    using i64 = int64_t;

    using f32 = float32;
    using f64 = float64;
    using flt_max = float_max;

    using cstring = const char*;

    using utf8 = char;
    using utf16 = wchar_t;

    using uint = uint32;

    using byte = uint8;

    using bitfield8 = byte;
    using bitfield16 = uint16;
    using bitfield32 = uint32;
    using bitfield64 = uint64;

    using priority_type = int8;
    #define default_priority 0
    #define PRIORITY_MAX CHAR_MAX
    #define PRIORITY_MIN CHAR_MIN

    using id_type = ptr_type;

    inline namespace literals
    {
        consteval id_type operator""_id(const uint64 value) noexcept
        {
            return static_cast<::rsl::id_type>(value);
        }
    } // namespace literals

#define invalid_id 0

    union alignas(16) id128
    {
        uint64 data64[2];
        uint32 data32[4];
        uint8 data8[16];
    };

    constexpr bool operator==(const id128& lhs, const id128& rhs) noexcept
    {
        return lhs.data64[0] == rhs.data64[0] && lhs.data64[1] == rhs.data64[1];
    }

    constexpr id128 zero_id_128 = { .data64 = { 0ull, 0ull } };

    struct alignas(16) guid_v4
    {
        uint64 randomA : 48;
        const uint64 version : 4 = 0b0100;
        uint64 randomB : 12;
        const uint64 variant : 2 = 0b10;
        uint64 randomC : 62;
    };

    struct alignas(16) guid_v5
    {
        uint64 sha1High : 48;
        const uint64 version : 4 = 0b0101;
        uint64 sha1Mid : 12;
        const uint64 variant : 2 = 0b10;
        uint64 sha1Low : 62;
    };

    struct alignas(16) guid_v6
    {
        uint64 timeHigh : 32;
        uint64 timeMid : 16;
        const uint64 version : 4 = 0b0110;
        uint64 timeLow : 12;
        const uint64 variant : 2 = 0b10;
        uint64 clockSeq : 14;
        uint64 node : 48;
    };

    struct alignas(16) guid_v7
    {
        uint64 unixMs : 48;
        const uint64 version : 4 = 0b0111;
        uint64 randomA : 12;
        const uint64 variant : 2 = 0b10;
        uint64 randomB : 62;
    };

    struct alignas(16) guid_v8
    {
        uint64 customA : 48;
        const uint64 version : 4 = 0b1000;
        uint64 customB : 12;
        const uint64 variant : 2 = 0b10;
        uint64 customC : 62;
    };

    
RYTHE_MSVC_SUPPRESS_WARNING_WITH_PUSH(4201)
    union alignas(16) guid_type
    {
        id128 id;
        guid_v4 v4;
        guid_v5 v5;
        guid_v6 v6;
        guid_v7 v7;
        guid_v8 v8;
        struct
        {
            uint64 dataA : 48;
            uint64 version : 4;
            uint64 dataB : 12;
            uint64 variant : 2;
            uint64 dataC : 62;
        };
    };
RYTHE_MSVC_SUPPRESS_WARNING_POP

    constexpr bool operator==(const guid_type& lhs, const guid_type& rhs) noexcept
    {
        return lhs.id == rhs.id;
    }

    constexpr guid_type invalid_guid = { .id = zero_id_128 };
    constexpr guid_type max_guid = { .id = { .data64 = { 0xFFFFFFFFFFFFFFFFull, 0xFFFFFFFFFFFFFFFFull } } };

    namespace internal
    {
        constexpr bool is_hex_char(const char value) noexcept
        {
            return ((value >= '0') && (value <= '9')) || ((value >= 'a') && (value <= 'f')) || ((value >= 'A') && (value <= 'F'));
        }

        constexpr uint8 parse_hex_nibble(const char value) noexcept
        {
            if ((value >= '0') && (value <= '9'))
            {
                return static_cast<uint8>(value - '0');
            }
            else if ((value >= 'a') && (value <= 'f'))
            {
                return static_cast<uint8>(10 + value - 'a');
            }
            else if ((value >= 'A') && (value <= 'F'))
            {
                return static_cast<uint8>(10 + value - 'A');
            }

            return 0u;
        }

        constexpr uint8 parse_hex_byte(cstring str) noexcept
        {
            return static_cast<uint8>(parse_hex_nibble(str[0u]) << 4u) + parse_hex_nibble(str[1u]);
        }
    }

    // xxxxxxxx-xxxx-Vxxx-wxxx-xxxxxxxxxxxx
    constexpr id128 parse_id128(cstring str, size_type size) noexcept
    {
        // It's hard to beat asm of simple code
        if (
            size == 36ull &&
            internal::is_hex_char(str[0]) &&
            internal::is_hex_char(str[1]) &&
            internal::is_hex_char(str[2]) &&
            internal::is_hex_char(str[3]) &&
            internal::is_hex_char(str[4]) &&
            internal::is_hex_char(str[5]) &&
            internal::is_hex_char(str[6]) &&
            internal::is_hex_char(str[7]) &&
            str[8] == '-' &&
            internal::is_hex_char(str[9]) &&
            internal::is_hex_char(str[10]) &&
            internal::is_hex_char(str[11]) &&
            internal::is_hex_char(str[12]) &&
            str[13] == '-' &&
            internal::is_hex_char(str[14]) &&
            internal::is_hex_char(str[15]) &&
            internal::is_hex_char(str[16]) &&
            internal::is_hex_char(str[17]) &&
            str[18] == '-' &&
            internal::is_hex_char(str[19]) &&
            internal::is_hex_char(str[20]) &&
            internal::is_hex_char(str[21]) &&
            internal::is_hex_char(str[22]) &&
            str[23] == '-' &&
            internal::is_hex_char(str[24]) &&
            internal::is_hex_char(str[25]) &&
            internal::is_hex_char(str[26]) &&
            internal::is_hex_char(str[27]) &&
            internal::is_hex_char(str[28]) &&
            internal::is_hex_char(str[29]) &&
            internal::is_hex_char(str[30]) &&
            internal::is_hex_char(str[31]) &&
            internal::is_hex_char(str[32]) &&
            internal::is_hex_char(str[33]) &&
            internal::is_hex_char(str[34]) &&
            internal::is_hex_char(str[35])
            )
        {
            return { .data8 = {
                    internal::parse_hex_byte(str + 0ull),
                    internal::parse_hex_byte(str + 2ull),
                    internal::parse_hex_byte(str + 4ull),
                    internal::parse_hex_byte(str + 6ull),
                    internal::parse_hex_byte(str + 9ull),
                    internal::parse_hex_byte(str + 11ull),
                    internal::parse_hex_byte(str + 14ull),
                    internal::parse_hex_byte(str + 16ull),
                    internal::parse_hex_byte(str + 19ull),
                    internal::parse_hex_byte(str + 21ull),
                    internal::parse_hex_byte(str + 24ull),
                    internal::parse_hex_byte(str + 26ull),
                    internal::parse_hex_byte(str + 28ull),
                    internal::parse_hex_byte(str + 30ull),
                    internal::parse_hex_byte(str + 32ull),
                    internal::parse_hex_byte(str + 34ull),
            } };
        }

        return {};
    }

    inline namespace literals
    {

        // xxxxxxxx-xxxx-Vxxx-wxxx-xxxxxxxxxxxx
        consteval id128 operator""_id128(cstring str, size_type size) noexcept
        {
            return parse_id128(str, size);
        }

        // xxxxxxxx-xxxx-Vxxx-wxxx-xxxxxxxxxxxx
        consteval guid_type operator""_guid(cstring str, size_type size) noexcept
        {
            if ((str[14] >= '1' && str[14] <= '8') || (str[14] == 'f' || str[14] == 'F'))
            {
                return { .id = parse_id128(str, size) };
            }

            return invalid_guid;
        }
    } // namespace literals

    enum npos_type : size_type {};

    constexpr npos_type npos = static_cast<npos_type>(-1);
} // namespace rsl

