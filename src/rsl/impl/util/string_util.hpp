#pragma once
#include "container_util.hpp"

#include "../containers/array.hpp"
#include "../containers/string.hpp"
#include "../containers/views.hpp"
#include "error_handling.hpp"

namespace rsl
{
    [[nodiscard]] [[rythe_always_inline]] constexpr bool is_white_space(char c) noexcept;
    [[nodiscard]] [[rythe_always_inline]] constexpr bool is_line_break(char c) noexcept;

    template <weakly_equality_comparable_with<char> TokenType>
    [[nodiscard]] [[rythe_always_inline]] constexpr dynamic_array<string_view>
            split_string_at(string_view str, const TokenType& token, bool ignoreEmptySegments = false) noexcept;

    template <char Token, char... Tokens>
    [[nodiscard]] [[rythe_always_inline]] constexpr dynamic_array<string_view>
            split_string_at(string_view str, bool ignoreEmptySegments = false) noexcept;

    template <contiguous_container_like Range>
    [[nodiscard]] [[rythe_always_inline]] constexpr dynamic_string join_strings_with(
            const Range& elements,
            string_view delimiters
            ) noexcept;
    template <const char* const Delim, contiguous_container_like Range>
    [[nodiscard]] [[rythe_always_inline]] constexpr dynamic_string join_strings_with(const Range& elements) noexcept;
    template <contiguous_container_like Range>
    [[nodiscard]] [[rythe_always_inline]] constexpr dynamic_string join_strings_with(
            const Range& elements,
            char delimiter
            ) noexcept;
    template <const char Delimiter, contiguous_container_like Range>
    [[nodiscard]] [[rythe_always_inline]] constexpr dynamic_string join_strings_with(const Range& elements) noexcept;
        
    [[nodiscard]] [[rythe_always_inline]] constexpr bool string_starts_with(string_view str, string_view key) noexcept;
    [[nodiscard]] [[rythe_always_inline]] constexpr bool string_ends_with(string_view str, string_view key) noexcept;

    [[nodiscard]] [[rythe_always_inline]] constexpr string_view trim_left(string_view str) noexcept;
    [[nodiscard]] [[rythe_always_inline]] constexpr string_view trim_right(string_view str) noexcept;
    [[nodiscard]] [[rythe_always_inline]] constexpr string_view trim(string_view str) noexcept;

    template <weakly_equality_comparable_with<char> C>
    [[nodiscard]] [[rythe_always_inline]] constexpr string_view trim_left(string_view str, const C& key) noexcept;
    template <weakly_equality_comparable_with<char> C>
    [[nodiscard]] [[rythe_always_inline]] constexpr string_view trim_right(string_view str, const C& key) noexcept;
    template <weakly_equality_comparable_with<char> C>
    [[nodiscard]] [[rythe_always_inline]] constexpr string_view trim(string_view str, const C& key) noexcept;

    template <invocable<bool(char)> Func>
    [[nodiscard]] [[rythe_always_inline]] constexpr string_view trim_left(string_view str, Func&& comparer) noexcept;
    template <invocable<bool(char)> Func>
    [[nodiscard]] [[rythe_always_inline]] constexpr string_view trim_right(string_view str, Func&& comparer) noexcept;
    template <invocable<bool(char)> Func>
    [[nodiscard]] [[rythe_always_inline]] constexpr string_view trim(string_view str, Func&& comparer) noexcept;

    enum struct [[rythe_closed_enum]] parse_error : errc
    {
        no_error = no_error_code,
        invalid_string,
        end_of_value_reached,
    };

    template <>
    constexpr string_view default_error_message<parse_error>(const parse_error err)
    {
        switch (err)
        {
            case parse_error::no_error: return "No error.";
            case parse_error::invalid_string: return "Invalid string.";
            default: return "Unknown parse_error.";
        }
    }

    [[nodiscard]] [[rythe_always_inline]] result<uint64> parse_uint64(string_view str) noexcept;
    [[nodiscard]] [[rythe_always_inline]] result<int64> parse_int64(string_view str) noexcept;
    template <integer_type Integer>
    [[nodiscard]] [[rythe_always_inline]] result<Integer> parse_int(string_view str) noexcept;
} // namespace rsl

#include "string_util.inl"
