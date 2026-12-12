#pragma once

namespace rsl
{
    constexpr bool is_white_space(const char c) noexcept
    {
        return white_space{} == c;
    }

    constexpr bool is_line_break(const char c) noexcept
    {
        return line_break{} == c;
    }

    template <weakly_equality_comparable_with<char> TokenType>
    constexpr dynamic_array<string_view> split_string_at(string_view str, const TokenType& token, bool ignoreEmptySegments) noexcept
    {
        dynamic_array<string_view> result;

        size_type start = 0;
        size_type end;
        while ((end = linear_search(str.subview(start), token)) != npos)
        {
            if (!ignoreEmptySegments || end != 0ull)
            {
                result.push_back(str.subview(start, end));
            }
            start += end + 1ull;
        }

        if (start < str.size())
        {
            result.push_back(str.subview(start, end));
        }

        return result;
    }

    template <char Token, char... Tokens>
    constexpr dynamic_array<string_view> split_string_at(const string_view str, bool ignoreEmptySegments) noexcept
    {
        static constexpr char delimData[] = { Token, Tokens... };
        static constexpr string_view delimiters = delimData;

        dynamic_array<string_view> result;

        size_type start = 0;
        size_type end;
        while ((end = linear_search_collection(str.subview(start), delimiters, start)) != npos)
        {
            if (!ignoreEmptySegments || end != 0ull)
            {
                result.push_back(str.subview(start, end));
            }
            start += end + 1ull;
        }

        if (start < str.size())
        {
            result.push_back(str.subview(start, end));
        }

        return result;
    }

    template <contiguous_container_like Range>
    constexpr dynamic_string join_strings_with(const Range& elements, const string_view delimiters) noexcept
    {
        if (elements.is_empty())
        {
            return dynamic_string{};
        }

        size_type resultSize = elements.size() < 2ull ? 0ull : delimiters.size() * (elements.size() - 1ull);
        for (const auto& element : elements)
        {
            resultSize += view_from_stringish(element).size();
        }

        dynamic_string result = dynamic_string::create_reserved(resultSize);
        for (size_type i = 0; i < elements.size() - 1ull; i++)
        {
            result.append(view_from_stringish(elements[i]));
            result.append(delimiters);
        }
        result.append(elements.at(elements.size() - 1ull));

        return result;
    }

    template <const char* Delim, contiguous_container_like Range>
    constexpr dynamic_string join_strings_with(const Range& elements) noexcept
    {
        static constexpr string_view delimiters = string_view::from_string_length(Delim);
        return join_strings_with(elements, delimiters);
    }

    template <contiguous_container_like Range>
    constexpr dynamic_string join_strings_with(const Range& elements, const char delimiter) noexcept
    {
        return join_strings_with(elements, string_view::from_value(delimiter));
    }

    template <char Delimiter, contiguous_container_like Range>
    constexpr dynamic_string join_strings_with(const Range& elements) noexcept
    {
        return join_strings_with(elements, Delimiter);
    }

    constexpr bool string_starts_with(string_view str, string_view key) noexcept
    {
        return str.size() >= key.size() && str.subview(0ull, key.size()) == key;
    }

    constexpr bool string_ends_with(string_view str, string_view key) noexcept
    {
        return str.size() >= key.size() && str.subview(str.size() - key.size(), key.size()) == key;
    }

    constexpr string_view trim_left(const string_view str) noexcept
    {
        return trim_left(str, white_space{});
    }

    constexpr string_view trim_right(const string_view str) noexcept
    {
        return trim_right(str, white_space{});
    }

    constexpr string_view trim(const string_view str) noexcept
    {
        return trim_left(trim_right(str));
    }

    template <weakly_equality_comparable_with<char> C>
    constexpr string_view trim_left(const string_view str, const C& key) noexcept
    {
        const size_type offset = linear_search_not_eq(str, key);
        if (offset == npos)
        {
            return {};
        }

        return str.subview(offset);
    }

    template <weakly_equality_comparable_with<char> C>
    constexpr string_view trim_right(const string_view str, const C& key) noexcept
    {
        const size_type offset = reverse_linear_search_not_eq(str, key);
        if (offset == npos)
        {
            return {};
        }

        return str.subview(0ull, offset + 1ull);
    }

    template <weakly_equality_comparable_with<char> C>
    constexpr string_view trim(const string_view str, const C& key) noexcept
    {
        return trim_left(trim_right(str, key), key);
    }

    template <invocable<bool(char)> Func>
    constexpr string_view trim_left(const string_view str, Func&& comparer) noexcept
    {
        const size_type offset = linear_search_custom(str, [&](const char c) { return !comparer(c); });
        if (offset == npos)
        {
            return {};
        }

        return str.subview(offset);
    }

    template <invocable<bool(char)> Func>
    constexpr string_view trim_right(const string_view str, Func&& comparer) noexcept
    {
        const size_type offset = reverse_linear_search_custom(str, [&](const char c) { return !comparer(c); });
        if (offset == npos)
        {
            return {};
        }

        return str.subview(0ull, -offset);
    }

    template <invocable<bool(char)> Func>
    constexpr string_view trim(const string_view str, Func&& comparer) noexcept
    {
        return trim_left(trim_right(str, comparer), comparer);
    }

    inline result<uint64> parse_uint64(string_view str) noexcept
    {
        uint64 number = 0ull;
        uint64 orderOfMagnitude = 1ull;
        for (const utf8 ch : reverse_view(str))
        {
            if (is_white_space(ch))
            {
                continue;
            }

            const uint8 digit = to_digit(ch);
            if (digit == 0xFFu)
            {
                if (orderOfMagnitude == 1ull)
                {
                    return make_error(parse_error::invalid_string);
                }
                return make_partial_result<uint64>(make_error(parse_error::end_of_value_reached), number);
            }
            number += digit * orderOfMagnitude;
            orderOfMagnitude *= 10ull;
        }

        if (orderOfMagnitude == 1ull)
        {
            return make_error(parse_error::invalid_string);
        }

        return number;
    }

    inline result<int64> parse_int64(string_view str) noexcept
    {
        const bool isNegative = str[0] == '-';
        result<uint64> unsignedResult = parse_uint64(isNegative ? str.subview(1ull) : str);
        if (unsignedResult.has_errors())
        {
            return unsignedResult.propagate();
        }

        const int64 result = narrowing_cast<int64>(unsignedResult.value());
        return isNegative ? -result : result;
    }

    template <integer_type Integer>
    result<Integer> parse_int(const string_view str) noexcept
    {
        if constexpr (is_unsigned_v<Integer>)
        {
            result<uint64> result = parse_uint64(str);
            if (result.has_errors())
            {
                return result.propagate();
            }
            return narrowing_cast<Integer>(result.value());
        }
        else
        {
            result<int64> result = parse_int64(str);
            if (result.has_errors())
            {
                return result.propagate();
            }
            return narrowing_cast<Integer>(result.value());
        }
    }
} // namespace rsl
