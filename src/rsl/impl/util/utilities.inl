#if defined(RYTHE_MSVC)
    #include <intrin.h>
    #pragma intrinsic(_BitScanForward64)
    #pragma intrinsic(_BitScanReverse64)
#endif

namespace rsl
{
    enum struct [[rythe_closed_enum]] endian : uint16
    {
#if RYTHE_PLATFORM_WINDOWS
        little = 0,
        big = 1,
        native = little
#else
        little = __ORDER_LITTLE_ENDIAN__,
        big = __ORDER_BIG_ENDIAN__,
        native = __BYTE_ORDER__
#endif
    };

    namespace internal
    {
        // Compile time count leading zeros by binary search for most leading 1.
        // See "Hacker's Delight" section 5-3
        constexpr size_type constexpr_clz(const size_type mask)
        {
            size_type scan = mask;
            size_type leftSide;

            size_type count = 64ull;
            size_type binarySearchArea = 32ull;

            do
            {
                leftSide = static_cast<size_type>(scan >> binarySearchArea);
                if (leftSide != 0ull) // Left side is not empty.
                {
                    count -= binarySearchArea; // Subtract binary search area size from zero count, all of right side can be counted as not leading.
                    scan = leftSide;
                }
                binarySearchArea >>= 1ull; // Next iteration, shift by half of current iteration.
            }
            while (binarySearchArea != 0ull);

            return count - leftSide; // Left side is either 1 or 0.
        }
    }

    [[nodiscard]] [[rythe_always_inline]] constexpr size_type count_leading_zeros(const size_type mask) noexcept
    {
        static_assert(sizeof(size_type) == 8);
        if (is_constant_evaluated())
        {
            return internal::constexpr_clz(mask);
        }
        else
        {
#if defined(RYTHE_MSVC)
            unsigned long index;
            return _BitScanReverse64(&index, mask) ? static_cast<size_type>(63ull - index) : 64ull;
#elif defined(RYTHE_CLANG) || defined(RYTHE_GCC)
            return mask ? static_cast<size_type>(__builtin_clzll(mask)) : 64ull;
#else
            return npos;
#endif
        }
    }

    [[nodiscard]] [[rythe_always_inline]] constexpr size_type count_trailing_zeros(const size_type mask) noexcept
    {
        static_assert(sizeof(size_type) == 8);
        if (is_constant_evaluated())
        {
            // See "Hacker's Delight" section 5-4
            return 64ull - internal::constexpr_clz(~mask & mask - 1ull);
        }
        else
        {
#if defined(RYTHE_MSVC)
            unsigned long index;
            return _BitScanForward64(&index, mask) ? static_cast<size_type>(index) : 64ull;
#elif defined(RYTHE_CLANG) || defined(RYTHE_GCC)
            return mask ? static_cast<size_type>(__builtin_ctzll(mask)) : 64ull;
#else
            return npos;
#endif
        }
    }

    template <typename T, typename U>
    [[nodiscard]] constexpr T force_value_cast(U value)
    {
        static_assert(alignof(T) == alignof(U), "Illegal cast of unaligned types.");
        static_assert(sizeof(T) <= sizeof(U), "Illegal cast of non size similar types.");

        return *bit_cast<T*>(&value);
    }

    template <typename To, typename From>
    [[nodiscard]] [[rythe_always_inline]] constexpr To force_cast(From& f) noexcept
    {
        return *bit_cast<To*>(&f);
    }

    template <typename To, typename From>
    [[nodiscard]] [[rythe_always_inline]] constexpr To force_cast(const From& f) noexcept
    {
        return *bit_cast<To*>(&f);
    }

    template <arithmetic_type To, arithmetic_type From>
    [[nodiscard]] [[rythe_always_inline]] constexpr bool is_within_limits(const From& f) noexcept
    {
        if constexpr (is_signed_v<To> && is_signed_v<From>)
        {
            return f >= limits<To>::min && f <= limits<To>::max;
        }
        else if constexpr (is_unsigned_v<From>)
        {
            return f <= limits<To>::max;
        }
        else
        {
            return f >= static_cast<From>(0) && f <= limits<To>::max;
        }
    }

    template <arithmetic_type To, arithmetic_type From>
    [[nodiscard]] [[rythe_always_inline]] constexpr To narrowing_cast(const From& f) noexcept
    {
        rsl_assert_msg_soft_level_1(is_within_limits<To>(f), "Narrowing cast failed, value {} is out of range [{}, {}]", f, limits<To>::min, limits<To>::max)
        return static_cast<To>(f);
    }

    [[nodiscard]] [[rythe_always_inline]] constexpr size_type log2i(const size_type value) noexcept
    {
        return 8ull * sizeof(size_type) - count_leading_zeros(value) - 1ull;
    }
} // namespace rsl
