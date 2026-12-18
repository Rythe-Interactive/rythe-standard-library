namespace rsl
{
    template <typename T, typename... Others>
    constexpr void internal::variant_storage<T, Others...>::reset_unsafe(const size_type index) noexcept
    {
        if (index == 0)
        {
            factory<T>::destroy(&head, 1);
        }
        else
        {
            tail.reset_unsafe(index - 1);
        }
    }

    template <typename T, typename... Others>
    template <contained_by<type_sequence<T, Others...>> ValueType, typename... Args>
    constexpr ValueType& internal::variant_storage<T, Others...>::emplace_unsafe(Args&&... args)
            noexcept(is_nothrow_constructible_v<ValueType, Args...>)
    {
        if constexpr (is_same_v<ValueType, T>)
        {
            if (is_constant_evaluated())
            {
                head = ValueType(rsl::forward<Args>(args)...);
            }
            else
            {
                factory<ValueType>::construct(&head, 1, rsl::forward<Args>(args)...);
            }
            return head;
        }
        else
        {
            return tail.template emplace_unsafe<ValueType>(rsl::forward<Args>(args)...);
        }
    }

    template <typename T, typename... Others>
    template <contained_by<type_sequence<T, Others...>> ValueType>
    constexpr ValueType& internal::variant_storage<T, Others...>::get_unsafe() & noexcept
    {
        if constexpr (is_same_v<T, ValueType>)
        {
            return head;
        }
        else
        {
            return tail.template get<ValueType>();
        }
    }

    template <typename T, typename... Others>
    template <contained_by<type_sequence<T, Others...>> ValueType>
    constexpr const ValueType& internal::variant_storage<T, Others...>::get_unsafe() const& noexcept
    {
        if constexpr (is_same_v<T, ValueType>)
        {
            return head;
        }
        else
        {
            return tail.template get<ValueType>();
        }
    }

    template <typename T, typename... Others>
    template <contained_by<type_sequence<T, Others...>> ValueType>
    constexpr ValueType&& internal::variant_storage<T, Others...>::get_unsafe() && noexcept
    {
        if constexpr (is_same_v<T, ValueType>)
        {
            return rsl::move(head);
        }
        else
        {
            return rsl::move(tail.template get<ValueType>());
        }
    }

    template <typename T, typename... Others>
    template <contained_by<type_sequence<T, Others...>> ValueType>
    constexpr const ValueType&& internal::variant_storage<T, Others...>::get_unsafe() const&& noexcept
    {
        if constexpr (is_same_v<T, ValueType>)
        {
            return rsl::move(head);
        }
        else
        {
            return rsl::move(tail.template get<ValueType>());
        }
    }

    template <typename T, typename... Others>
    constexpr variant<T, Others...>::variant() noexcept
        : m_index(npos)
    {}

    template <typename T, typename... Others>
    constexpr variant<T, Others...>::variant(nullptr_type) noexcept
        : m_index(npos)
    {}

    template <typename T, typename... Others>
    constexpr variant<T, Others...>::~variant() noexcept
    {
        reset();
    }

    template <typename T, typename... Others>
    template <contained_by<type_sequence<T, Others...>> ValueType, typename... Args>
    constexpr variant<T, Others...> variant<T, Others...>::create_in_place(Args&&... args)
            noexcept(is_nothrow_constructible_v<ValueType, Args...>)
    {
        variant ret;
        ret.emplace<ValueType>(rsl::forward<Args>(args)...);
        return ret;
    }

    template <typename T, typename... Others>
    template <contained_by<type_sequence<T, Others...>> ValueType>
    ValueType& variant<T, Others...>::get() & noexcept
    {
        rsl_assert_invalid_access(m_index == index_of_type<ValueType>);
        return m_storage.template get_unsafe<ValueType>();
    }

    template <typename T, typename... Others>
    template <contained_by<type_sequence<T, Others...>> ValueType>
    const ValueType& variant<T, Others...>::get() const& noexcept
    {
        rsl_assert_invalid_access(m_index == index_of_type<ValueType>);
        return m_storage.template get_unsafe<ValueType>();
    }

    template <typename T, typename... Others>
    template <contained_by<type_sequence<T, Others...>> ValueType>
    ValueType&& variant<T, Others...>::get() && noexcept
    {
        rsl_assert_invalid_access(m_index == index_of_type<ValueType>);
        return rsl::move(m_storage.template get_unsafe<ValueType>());
    }

    template <typename T, typename... Others>
    template <contained_by<type_sequence<T, Others...>> ValueType>
    const ValueType&& variant<T, Others...>::get() const&& noexcept
    {
        rsl_assert_invalid_access(m_index == index_of_type<ValueType>);
        return rsl::move(m_storage.template get_unsafe<ValueType>());
    }

    template <typename T, typename... Others>
    template <size_type I>
    variant<T, Others...>::type_at<I>& variant<T, Others...>::get() & noexcept
        requires(I < type_count)
    {
        rsl_assert_invalid_access(m_index == I);
        return m_storage.template get_unsafe<type_at<I>>();
    }

    template <typename T, typename... Others>
    template <size_type I>
    const variant<T, Others...>::type_at<I>& variant<T, Others...>::get() const& noexcept
        requires(I < type_count)
    {
        rsl_assert_invalid_access(m_index == I);
        return m_storage.template get_unsafe<type_at<I>>();
    }

    template <typename T, typename... Others>
    template <size_type I>
    variant<T, Others...>::type_at<I>&& variant<T, Others...>::get() && noexcept
        requires(I < type_count)
    {
        rsl_assert_invalid_access(m_index == I);
        return rsl::move(m_storage.template get_unsafe<type_at<I>>());
    }

    template <typename T, typename... Others>
    template <size_type I>
    const variant<T, Others...>::type_at<I>&& variant<T, Others...>::get() const&& noexcept
        requires(I < type_count)
    {
        rsl_assert_invalid_access(m_index == I);
        return rsl::move(m_storage.template get_unsafe<type_at<I>>());
    }

    template <typename T, typename... Others>
    constexpr bool variant<T, Others...>::holds_value() const noexcept
    {
        return m_index != npos;
    }

    template <typename T, typename... Others>
    constexpr variant<T, Others...>::operator bool() const noexcept
    {
        return holds_value();
    }

    template <typename T, typename... Others>
    template <contained_by<type_sequence<T, Others...>> ValueType, typename... Args>
    constexpr ValueType& variant<T, Others...>::emplace(Args&&... args) noexcept(is_nothrow_constructible_v<ValueType, Args...>)
    {
        reset();
        m_index = index_of_type<ValueType>;

        return m_storage.template emplace_unsafe<ValueType>(rsl::forward<Args>(args)...);
    }

    template <typename T, typename... Others>
    constexpr void variant<T, Others...>::reset() noexcept
    {
        if (m_index != npos)
        {
            m_storage.reset_unsafe(m_index);
            m_index = npos;
        }
    }
} // namespace rsl
