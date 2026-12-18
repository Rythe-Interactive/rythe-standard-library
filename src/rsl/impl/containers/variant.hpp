#pragma once

namespace rsl
{
    namespace internal
    {
        template <typename T, typename... Others>
        struct variant_storage
        {
            using types = type_sequence<T, Others...>;
            union
            {
                T head;
                variant_storage<Others...> tail;
            };

            [[rythe_always_inline]] constexpr void reset_unsafe(size_type index) noexcept;

            template <contained_by<types> ValueType, typename... Args>
            [[rythe_always_inline]] constexpr ValueType& emplace_unsafe(Args&&... args)
                    noexcept(is_nothrow_constructible_v<ValueType, Args...>);

            template <contained_by<types> ValueType>
            [[nodiscard]] [[rythe_always_inline]] constexpr ValueType& get_unsafe() & noexcept;
            template <contained_by<types> ValueType>
            [[nodiscard]] [[rythe_always_inline]] constexpr const ValueType& get_unsafe() const& noexcept;
            template <contained_by<types> ValueType>
            [[nodiscard]] [[rythe_always_inline]] constexpr ValueType&& get_unsafe() && noexcept;
            template <contained_by<types> ValueType>
            [[nodiscard]] [[rythe_always_inline]] constexpr const ValueType&& get_unsafe() const&& noexcept;
        };
    } // namespace internal

    template <typename T, typename... Others>
    struct variant
    {
        using types = type_sequence<T, Others...>;
        constexpr static size_type type_count = sizeof...(Others) + 1;

        template <size_type I>
        using type_at = types::template type_at<I>;
        template <contained_by<types> ValueType>
        constexpr static size_type index_of_type = types::template index_of_type<ValueType>;

        [[rythe_always_inline]] constexpr variant() noexcept;
        [[rythe_always_inline]] constexpr variant(nullptr_type) noexcept;
        [[rythe_always_inline]] constexpr ~variant() noexcept;

        template <contained_by<types> ValueType, typename... Args>
        [[rythe_always_inline]] constexpr static variant create_in_place(Args&&... args)
                noexcept(is_nothrow_constructible_v<ValueType, Args...>);

        template <contained_by<types> ValueType>
        [[nodiscard]] [[rythe_always_inline]] ValueType& get() & noexcept;
        template <contained_by<types> ValueType>
        [[nodiscard]] [[rythe_always_inline]] const ValueType& get() const& noexcept;
        template <contained_by<types> ValueType>
        [[nodiscard]] [[rythe_always_inline]] ValueType&& get() && noexcept;
        template <contained_by<types> ValueType>
        [[nodiscard]] [[rythe_always_inline]] const ValueType&& get() const&& noexcept;

        template <size_type I>
        [[nodiscard]] [[rythe_always_inline]] type_at<I>& get() & noexcept
            requires(I < type_count);
        template <size_type I>
        [[nodiscard]] [[rythe_always_inline]] const type_at<I>& get() const& noexcept
            requires(I < type_count);
        template <size_type I>
        [[nodiscard]] [[rythe_always_inline]] type_at<I>&& get() && noexcept
            requires(I < type_count);
        template <size_type I>
        [[nodiscard]] [[rythe_always_inline]] const type_at<I>&& get() const&& noexcept
            requires(I < type_count);

        [[nodiscard]] [[rythe_always_inline]] constexpr bool holds_value() const noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr operator bool() const noexcept;

        template <contained_by<types> ValueType, typename... Args>
        [[rythe_always_inline]] constexpr ValueType& emplace(Args&&... args) noexcept(is_nothrow_constructible_v<ValueType, Args...>);

        [[rythe_always_inline]] constexpr void reset() noexcept;

    private:
        using storage_type = internal::variant_storage<T, Others...>;
        storage_type m_storage;
        size_type m_index;
    };
} // namespace rsl

#include "variant.inl"
