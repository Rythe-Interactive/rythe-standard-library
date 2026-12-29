#pragma once
#include "../rsl_core.hpp"

namespace rsl
{
    namespace internal
    {
        [[nodiscard]] consteval int_max _ratio_abs(const int_max value) noexcept
        {
            return value < 0 ? -value : value;
        }

        [[nodiscard]] consteval int_max _ratio_sign_of(const int_max value) noexcept
        {
            return value < 0 ? -1 : 1;
        }

        [[nodiscard]] consteval int_max _ratio_greatest_common_divisor(int_max a, int_max b) noexcept
        {
            if (a == 0 && b == 0)
            {
                return 1; // contrary to mathematical convention; avoids division by 0
            }

            a = _ratio_abs(a);
            b = _ratio_abs(b);

            while (b != 0)
            {
                const int_max a2 = a;
                a = b;
                b = a2 % b;
            }

            return a;
        }
    }

    template <int_max Numerator, int_max Denominator = 1ll>
    struct ratio
    {
        static_assert(Denominator != 0, "zero denominator");
        static_assert(-INTMAX_MAX <= Numerator, "numerator too negative");
        static_assert(-INTMAX_MAX <= Denominator, "denominator too negative");

        static constexpr int_max numerator = internal::_ratio_sign_of(Numerator) * internal::_ratio_sign_of(Denominator) *
                internal::_ratio_abs(Numerator) / internal::_ratio_greatest_common_divisor(Numerator, Denominator);
        static constexpr int_max denominator =
                internal::_ratio_abs(Denominator) / internal::_ratio_greatest_common_divisor(Numerator, Denominator);
    };


    template <typename T>
    constexpr bool is_ratio_v = false;

    template <int_max Numerator, int_max Denominator>
    constexpr bool is_ratio_v<ratio<Numerator, Denominator>> = true;

    template <typename T>
    struct is_ratio : bool_constant<is_ratio_v<T>>
    {};

    template<typename T>
    concept ratio_type = is_ratio_v<T>;

    namespace internal
    {
        template<int_max LHS, int_max RHS>
        struct ratio_multiply_check
        {
            static_assert(_ratio_abs(LHS) <= (INTMAX_MAX / (RHS == 0 ? 1 : _ratio_abs(RHS))), "integer arithmetic overflow");
            static constexpr int_max value = LHS * RHS;
        };

        template <ratio_type LHS, ratio_type RHS>
        struct ratio_multiply_impl
        {
            static constexpr int_max gcd_x = _ratio_greatest_common_divisor(LHS::numerator, RHS::denominator);
            static constexpr int_max gcd_y = _ratio_greatest_common_divisor(RHS::numerator, LHS::denominator);

            static constexpr int_max numerator = ratio_multiply_check<LHS::numerator / gcd_x, RHS::numerator / gcd_y>::value;
            static constexpr int_max denominator = ratio_multiply_check<LHS::denominator / gcd_y, RHS::denominator / gcd_x>::value;

            using type = ratio<numerator, denominator>;
        };

        template <ratio_type Ratio>
        struct _ratio_inverse_impl;

        template <int_max Numerator, int_max Denominator>
        struct _ratio_inverse_impl<ratio<Numerator, Denominator>>
        {
            using type = ratio<Denominator, Numerator>;
        };
    } // namespace internal

    template <ratio_type Ratio>
    using ratio_inverse = internal::_ratio_inverse_impl<Ratio>::type;

    template <ratio_type LHS, ratio_type RHS> 
    using ratio_multiply = internal::ratio_multiply_impl<LHS, RHS>::type;

    template <ratio_type LHS, ratio_type RHS> 
    using ratio_divide = ratio_multiply<LHS, ratio_inverse<RHS>>;

    template<ratio_type Ratio, typename T>
    [[nodiscard]] [[rythe_always_inline]] constexpr T multiply_ratio(T src) noexcept
    {
        return narrowing_cast<T>((src * Ratio::numerator) / Ratio::denominator);
    }

    using atto  = ratio<1ll, 1000000000000000000ll>;
    using femto = ratio<1ll, 1000000000000000ll>;
    using pico  = ratio<1ll, 1000000000000ll>;
    using nano  = ratio<1ll, 1000000000ll>;
    using micro = ratio<1ll, 1000000ll>;
    using milli = ratio<1ll, 1000ll>;
    using centi = ratio<1ll, 100ll>;
    using deci  = ratio<1ll, 10ll>;
    using deca  = ratio<10ll, 1ll>;
    using hecto = ratio<100ll, 1ll>;
    using kilo  = ratio<1000ll, 1ll>;
    using mega  = ratio<1000000ll, 1ll>;
    using giga  = ratio<1000000000ll, 1ll>;
    using tera  = ratio<1000000000000ll, 1ll>;
    using peta  = ratio<1000000000000000ll, 1ll>;
    using exa   = ratio<1000000000000000000ll, 1ll>;
}
