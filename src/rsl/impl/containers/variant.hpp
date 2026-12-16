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

            template <contained_by<types> Other>
            Other& get() noexcept
            {
                if constexpr (is_same_v<T, Other>)
                {
                    return head;
                }
                else
                {
                    return tail.get<Other>();
                }
            }

            template <contained_by<types> Other>
            const Other& get() const noexcept
            {
                if constexpr (is_same_v<T, Other>)
                {
                    return head;
                }
                else
                {
                    return tail.get<Other>();
                }
            }
        };
    } // namespace internal

    template <typename T, typename... Others>
    struct variant
    {
        using types = type_sequence<T, Others...>;
        constexpr static size_type type_count = sizeof...(Others) + 1;

        template <size_type I>
        using type_at = types::type_at<I>;

        template <contained_by<types> Other>
        Other& get() noexcept
        {
            return m_storage.get<Other>();
        }

        template <contained_by<types> Other>
        const Other& get() const noexcept
        {
            return m_storage.get<Other>();
        }

        template <size_type I>
        type_at<I>& get() noexcept
            requires(I < type_count)
        {
            return m_storage.get<type_at<I>>();
        }

        template <size_type I>
        const type_at<I>& get() const noexcept
            requires(I < type_count)
        {
            return m_storage.get<type_at<I>>();
        }

    private:
        using storage_type = internal::variant_storage<T, Others...>;
        storage_type m_storage;
        size_type m_index;
    };
} // namespace rsl
