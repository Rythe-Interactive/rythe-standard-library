namespace rsl
{
    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr array_view<T, Iter, ConstIter>::array_view(std::initializer_list<value_type> initializerList)
        : m_src(initializerList.begin()),
          m_count(initializerList.size())
    {}

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    template <size_type N>
    constexpr array_view<T, Iter, ConstIter>::array_view(T (&arr)[N]) noexcept
        : m_src(arr),
          m_count(N)
    {
        if constexpr (char_type<value_type>)
        {
            if (m_src[m_count - 1] == static_cast<value_type>('\0'))
            {
                --m_count;
            }
        }
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr array_view<T, Iter, ConstIter>::operator array_view<const T, ConstIter>() const noexcept
        requires(!is_const_v<T>)
    {
        return array_view<const T, ConstIter>::from_buffer(m_src, m_count);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr array_view<T, Iter, ConstIter> array_view<T, Iter, ConstIter>::from_value(T& src) noexcept
    {
        return from_buffer(&src, 1ull);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    template <size_type N>
    constexpr array_view<T, Iter, ConstIter> array_view<T, Iter, ConstIter>::from_array(T (&arr)[N]) noexcept
    {
        return array_view(arr);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr array_view<T, Iter, ConstIter> array_view<T, Iter, ConstIter>::from_buffer(T* ptr, size_type count) noexcept
    {
        array_view result;
        result.m_src = ptr;
        result.m_count = count;
        return result;
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    template <not_same_as<T> Other>
    constexpr array_view<T, Iter, ConstIter> array_view<T, Iter, ConstIter>::from_buffer(Other* ptr, const size_type count) noexcept
        requires same_as<byte, remove_cvr_t<T>> && (is_const_v<T> || !is_const_v<Other>)
    {
        array_view result;
        if (is_constant_evaluated())
        {
            result.m_src = static_cast<T*>(ptr);
        }
        else
        {
            result.m_src = bit_cast<T*>(ptr);
        }

        result.m_count = count * sizeof(Other);
        return result;
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    template <contiguous_iterator It>
    constexpr array_view<T, Iter, ConstIter> array_view<T, Iter, ConstIter>::from_iterator_pair(It first, It last)
            noexcept(iter_noexcept_deref<It> && iter_noexcept_diff<It>)
        requires same_as<iter_pointer_t<It>, T*>
    {
        return from_buffer(&(*first), last - first);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr array_view<T, Iter, ConstIter> array_view<T, Iter, ConstIter>::from_string_length(T* str, const T terminator) noexcept
        requires char_type<T>
    {
        return from_buffer(str, string_length(str, terminator));
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr bool array_view<T, Iter, ConstIter>::operator==(const array_view& rhs) const noexcept
    {
        if (this->size() != rhs.size())
        {
            return false;
        }

        for (size_type i = 0; i < this->size(); ++i)
        {
            if (this->at(i) != rhs.at(i))
            {
                return false;
            }
        }

        return true;
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr bool array_view<T, Iter, ConstIter>::operator!=(const array_view& rhs) const noexcept
    {
        return !(*this == rhs);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    template <size_type N>
    constexpr bool array_view<T, Iter, ConstIter>::operator==(const value_type (&rhs)[N]) const noexcept
    {
        if (this->size() != N)
        {
            return false;
        }

        for (size_type i = 0; i < this->size(); ++i)
        {
            if (this->at(i) != rhs[i])
            {
                return false;
            }
        }

        return true;
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    template <size_type N>
    constexpr bool array_view<T, Iter, ConstIter>::operator!=(const value_type (&rhs)[N]) const noexcept
    {
        return !(*this == rhs);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::iterator_type array_view<T, Iter, ConstIter>::begin() noexcept
    {
        return iterator_type(m_src);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::const_iterator_type array_view<T, Iter, ConstIter>::begin() const noexcept
    {
        return cbegin();
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::const_iterator_type array_view<T, Iter, ConstIter>::cbegin() const noexcept
    {
        return const_iterator_type(m_src);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::iterator_type array_view<T, Iter, ConstIter>::end() noexcept
    {
        return iterator_type(m_src + m_count);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::const_iterator_type array_view<T, Iter, ConstIter>::end() const noexcept
    {
        return cend();
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::const_iterator_type array_view<T, Iter, ConstIter>::cend() const noexcept
    {
        return const_iterator_type(m_src + m_count);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::reverse_iterator_type array_view<T, Iter, ConstIter>::rbegin() noexcept
    {
        return reverse_iterator(end());
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::const_reverse_iterator_type
            array_view<T, Iter, ConstIter>::rbegin() const noexcept
    {
        return crbegin();
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::const_reverse_iterator_type
            array_view<T, Iter, ConstIter>::crbegin() const noexcept
    {
        return const_reverse_iterator_type(cend());
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::reverse_iterator_type array_view<T, Iter, ConstIter>::rend() noexcept
    {
        return reverse_iterator(begin());
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::const_reverse_iterator_type
            array_view<T, Iter, ConstIter>::rend() const noexcept
    {
        return crend();
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::const_reverse_iterator_type
            array_view<T, Iter, ConstIter>::crend() const noexcept
    {
        return const_reverse_iterator_type(cbegin());
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::reference array_view<T, Iter, ConstIter>::front()
    {
        return at(0);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::const_reference array_view<T, Iter, ConstIter>::front() const
    {
        return at(0);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::reference array_view<T, Iter, ConstIter>::back()
    {
        return at(m_count - 1);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::const_reference array_view<T, Iter, ConstIter>::back() const
    {
        return at(m_count - 1);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::reference array_view<T, Iter, ConstIter>::at(size_type pos)
    {
        return *(begin() + pos);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::const_reference array_view<T, Iter, ConstIter>::at(size_type pos) const
    {
        return *(cbegin() + pos);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::reference array_view<T, Iter, ConstIter>::operator[](const size_type n)
    {
        return at(n);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::const_reference
            array_view<T, Iter, ConstIter>::operator[](const size_type n) const
    {
        return at(n);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::pointer array_view<T, Iter, ConstIter>::data() noexcept
    {
        return m_src;
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr typename array_view<T, Iter, ConstIter>::const_pointer array_view<T, Iter, ConstIter>::data() const noexcept
    {
        return m_src;
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr size_type array_view<T, Iter, ConstIter>::size() const noexcept
    {
        return m_count;
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr size_type array_view<T, Iter, ConstIter>::size_bytes() const noexcept
    {
        return m_count * sizeof(value_type);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr bool array_view<T, Iter, ConstIter>::is_empty() const noexcept
    {
        return m_count == 0 || m_src == nullptr;
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr bool array_view<T, Iter, ConstIter>::is_valid() const noexcept
    {
        return m_src != nullptr;
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr array_view<T, Iter, ConstIter>
            array_view<T, Iter, ConstIter>::subview(const size_type offset, diff_type count) const noexcept
    {
        if (offset >= m_count)
        {
            return {};
        }

        if (count < 0ll)
        {
            count = m_count + count;
        }

        const diff_type maxCount = m_count - offset;
        if (count > maxCount)
        {
            count = maxCount;
        }

        if (count < 0ll)
        {
            count = 0ull;
        }

        return array_view::from_buffer(m_src + offset, count);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr void array_view<T, Iter, ConstIter>::set_data(const pointer data, const size_type count) noexcept
    {
        m_src = count == 0ull ? nullptr : data;
        m_count = data == nullptr ? 0ull : count;
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    constexpr void array_view<T, Iter, ConstIter>::reset() noexcept
    {
        m_src = nullptr;
        m_count = 0ull;
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    array_view<T, Iter, ConstIter>::operator array_view<const byte>() const noexcept
        requires not_same_as<remove_const_t<value_type>, byte>
    {
        return byte_view::from_buffer(bit_cast<const byte*>(m_src), sizeof(value_type) * m_count);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    array_view<T, Iter, ConstIter>::operator array_view<byte>() noexcept
        requires not_same_as<value_type, byte>
    {
        return mutable_byte_view::from_buffer(bit_cast<byte*>(m_src), sizeof(value_type) * m_count);
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    template <typename OtherType>
    array_view<add_const_t<OtherType>> array_view<T, Iter, ConstIter>::cast() const noexcept
        requires same_as<remove_const_t<value_type>, byte>
    {
        return array_view<add_const_t<OtherType>>::from_buffer(bit_cast<add_const_t<OtherType>*>(m_src), m_count / sizeof(OtherType));
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter>
    template <typename OtherType>
    array_view<OtherType> array_view<T, Iter, ConstIter>::cast() noexcept
        requires same_as<value_type, byte>
    {
        return array_view<OtherType>::from_buffer(bit_cast<OtherType*>(m_src), m_count / sizeof(OtherType));
    }

    template <
            contiguous_container_like ArrayType,
            weakly_equality_comparable_with<container_value_type<ArrayType>> Comparable,
            convertible_to<container_value_type<ArrayType>> Replacement>
    constexpr size_type linear_search_and_replace(
            ArrayType& arr, const Comparable& key, const Replacement& replacement, size_type offset, size_type endSearch) noexcept
    {
        size_type count = 0ull;
        size_type index;
        while ((index = linear_search(view(arr).subview(offset, endSearch), key)) != npos)
        {
            index += offset;
            arr[index] = replacement;
            offset = index + 1ull;
            ++count;
        }

        return count;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            weakly_equality_comparable_with<T> C,
            contiguous_iterator CIter,
            contiguous_iterator CConstIter>
    constexpr size_type linear_search_sequence(array_view<T, Iter, ConstIter> arr, array_view<C, CIter, CConstIter> key) noexcept
    {
        if (key.size() > arr.size()) [[unlikely]]
        {
            return npos;
        }

        if (key.is_empty()) [[unlikely]]
        {
            return 0ull;
        }

        Iter endIter = arr.end();
        CIter keyBegin = key.begin();
        CIter keyEnd = key.end();

        CIter keyIter = keyBegin;
        size_type offset = 0ull;
        for (auto iter = arr.begin(); iter != endIter; ++iter)
        {
            if (*iter == *keyIter || *keyIter == *iter)
            {
                ++keyIter;
            }
            else
            {
                keyIter = keyBegin;
            }

            if (keyIter == keyEnd)
            {
                return offset - (key.size() - 1ull);
            }
            ++offset;
        }

        return npos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            weakly_equality_comparable_with<T> C,
            contiguous_iterator CIter,
            contiguous_iterator CConstIter>
    constexpr size_type
            reverse_linear_search_sequence(array_view<T, Iter, ConstIter> arr, array_view<C, CIter, CConstIter> key) noexcept
    {
        if (key.size() > arr.size()) [[unlikely]]
        {
            return npos;
        }

        if (key.is_empty()) [[unlikely]]
        {
            return arr.size() - 1ull;
        }

        using reverse_iter = typename array_view<T, Iter, ConstIter>::reverse_iterator_type;
        reverse_iter endIter = arr.rend();
        auto keyBegin = key.rbegin();
        auto keyEnd = key.rend();

        reverse_iter keyIter = keyBegin;
        size_type offset = 0ull;
        for (auto iter = arr.rbegin(); iter != endIter; ++iter)
        {
            if (*iter == *keyIter || *keyIter == *iter)
            {
                ++keyIter;
            }
            else
            {
                keyIter = keyBegin;
            }

            ++offset;
            if (keyIter == keyEnd)
            {
                return arr.size() - offset;
            }
        }

        return npos;
    }

    // TODO(Rowan): Implement a better search algo
    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            weakly_equality_comparable_with<T> C,
            contiguous_iterator CIter,
            contiguous_iterator CConstIter>
    constexpr size_type linear_search_collection(array_view<T, Iter, ConstIter> arr, array_view<C, CIter, CConstIter> key) noexcept
    {
        Iter endIter = arr.end();
        size_type offset = 0ull;
        for (auto iter = arr.begin(); iter != endIter; ++iter)
        {
            for (auto it = key.begin(); it != key.end(); ++it)
            {
                if (*iter == *it || *it == *iter)
                {
                    return offset;
                }
            }
            ++offset;
        }
        return npos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            weakly_equality_comparable_with<T> C,
            contiguous_iterator CIter,
            contiguous_iterator CConstIter>
    constexpr size_type
            linear_search_outside_collection(array_view<T, Iter, ConstIter> arr, array_view<C, CIter, CConstIter> key) noexcept
    {
        Iter endIter = arr.end();
        size_type offset = 0ull;
        for (auto iter = arr.begin(); iter != endIter; ++iter)
        {
            bool found = true;
            for (auto it = key.begin(); it != key.end(); ++it)
            {
                if (*iter == *it || *it == *iter)
                {
                    found = false;
                    break;
                }
            }

            if (found)
            {
                return offset;
            }

            ++offset;
        }
        return npos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            weakly_equality_comparable_with<T> C,
            contiguous_iterator CIter,
            contiguous_iterator CConstIter>
    constexpr size_type
            reverse_linear_search_collection(array_view<T, Iter, ConstIter> arr, array_view<C, CIter, CConstIter> key) noexcept
    {
        using reverse_iter = typename array_view<T, Iter, ConstIter>::reverse_iterator_type;
        reverse_iter endIter = arr.rend();
        auto keyBegin = key.begin();
        auto keyEnd = key.end();

        size_type offset = 0ull;
        for (auto iter = arr.rbegin(); iter != endIter; ++iter)
        {
            ++offset;
            for (auto it = keyBegin; it != keyEnd; ++it)
            {
                if (*iter == *it || *it == *iter)
                {
                    return arr.size() - offset;
                }
            }
        }
        return npos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            weakly_equality_comparable_with<T> C,
            contiguous_iterator CIter,
            contiguous_iterator CConstIter>
    constexpr size_type
            reverse_linear_search_outside_collection(array_view<T, Iter, ConstIter> arr, array_view<C, CIter, CConstIter> key) noexcept
    {
        using reverse_iter = typename array_view<T, Iter, ConstIter>::reverse_iterator_type;
        reverse_iter endIter = arr.rend();
        auto keyBegin = key.begin();
        auto keyEnd = key.end();

        size_type offset = 0ull;
        for (auto iter = arr.rbegin(); iter != endIter; ++iter)
        {
            bool found = true;
            for (auto it = keyBegin; it != keyEnd; ++it)
            {
                if (*iter == *it || *it == *iter)
                {
                    found = false;
                    break;
                }
            }

            ++offset;
            if (found)
            {
                return arr.size() - offset;
            }
        }
        return npos;
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter, weakly_equality_comparable_with<T> C>
    constexpr size_type linear_search(array_view<T, Iter, ConstIter> arr, const C& key) noexcept
    {
        return linear_search_collection(arr, array_view<const C>::from_value(key));
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter, weakly_equality_comparable_with<T> C>
    constexpr size_type linear_search_not_eq(array_view<T, Iter, ConstIter> arr, const C& key) noexcept
    {
        return linear_search_outside_collection(arr, array_view<const C>::from_value(key));
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter, weakly_equality_comparable_with<T> C>
    constexpr size_type reverse_linear_search(array_view<T, Iter, ConstIter> arr, const C& key) noexcept
    {
        return reverse_linear_search_collection(arr, array_view<const C>::from_value(key));
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter, weakly_equality_comparable_with<T> C>
    constexpr size_type reverse_linear_search_not_eq(array_view<T, Iter, ConstIter> arr, const C& key) noexcept
    {
        return reverse_linear_search_outside_collection(arr, array_view<const C>::from_value(key));
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter, typename Func>
    constexpr size_type linear_search_custom(array_view<T, Iter, ConstIter> arr, Func&& comparer) noexcept
    {
        Iter endIter = arr.end();
        size_type offset = 0ull;
        for (auto iter = arr.begin(); iter != endIter; ++iter)
        {
            if (comparer(*iter))
            {
                return offset;
            }
            ++offset;
        }
        return npos;
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter, typename Func>
    constexpr size_type reverse_linear_search_custom(array_view<T, Iter, ConstIter> arr, Func&& comparer) noexcept
    {
        using reverse_iter = typename array_view<T, Iter, ConstIter>::reverse_iterator_type;
        reverse_iter endIter = arr.rend();
        size_type offset = 0ull;
        for (auto iter = arr.rbegin(); iter != endIter; ++iter)
        {
            ++offset;
            if (comparer(*iter))
            {
                return arr.size() - offset;
            }
        }
        return npos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            weakly_equality_comparable_with<T> C,
            contiguous_iterator CIter,
            contiguous_iterator CConstIter>
    constexpr size_type
            linear_count_sequence(const array_view<T, Iter, ConstIter> arr, const array_view<C, CIter, CConstIter> key) noexcept
    {
        const size_type keyLength = key.size();
        const size_type strLength = arr.size();

        size_type count = 0ull;
        size_type i = linear_search_sequence(arr, key) + keyLength;

        while (i <= strLength)
        {
            count++;
            i += linear_search_sequence(arr.subview(i), key) + keyLength;
        }

        return count;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            weakly_equality_comparable_with<T> C,
            contiguous_iterator CIter,
            contiguous_iterator CConstIter>
    constexpr size_type
            linear_count_collection(const array_view<T, Iter, ConstIter> arr, const array_view<C, CIter, CConstIter> key) noexcept
    {
        const size_type strLength = arr.size();

        size_type count = 0ull;
        size_type i = linear_search_collection(arr, key) + 1ull;
        while (i < strLength)
        {
            count++;
            i += linear_search_collection(arr.subview(i), key) + 1ull;
        }

        return count;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            weakly_equality_comparable_with<T> C,
            contiguous_iterator CIter,
            contiguous_iterator CConstIter>
    constexpr size_type linear_count_outside_collection(
            const array_view<T, Iter, ConstIter> arr, const array_view<C, CIter, CConstIter> key) noexcept
    {
        const size_type strLength = arr.size();

        size_type count = 0ull;
        size_type i = linear_search_outside_collection(arr, key) + 1ull;
        while (i < strLength)
        {
            count++;
            i += linear_search_outside_collection(arr.subview(i), key) + 1ull;
        }

        return count;
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter, weakly_equality_comparable_with<T> C>
    constexpr size_type linear_count(const array_view<T, Iter, ConstIter> arr, const C& key) noexcept
    {
        const size_type strLength = arr.size();

        size_type count = 0ull;
        size_type i = linear_search(arr, key) + 1ull;
        while (i < strLength)
        {
            count++;
            i += linear_search(arr.subview(i), key) + 1ull;
        }

        return count;
    }

    template <typename T, contiguous_iterator Iter, contiguous_iterator ConstIter, weakly_equality_comparable_with<T> C>
    constexpr size_type linear_count_not_eq(const array_view<T, Iter, ConstIter> arr, const C& key) noexcept
    {
        const size_type strLength = arr.size();

        size_type count = 0ull;
        size_type i = linear_search_not_eq(arr, key) + 1ull;
        while (i < strLength)
        {
            count++;
            i += linear_search_not_eq(arr.subview(i), key) + 1ull;
        }

        return count;
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr iterator_view<Iter, ConstIter>::iterator_view(iterator_type start, iterator_type end) noexcept
        : m_start(start),
          m_end(end)
    {}

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr iterator_view<Iter, ConstIter>::iterator_view(pointer ptr, size_type count) noexcept
        requires same_as<Iter, pointer>
        : m_start(ptr),
          m_end(ptr + count)
    {}

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    template <size_type N>
    constexpr iterator_view<Iter, ConstIter>::iterator_view(value_type (&arr)[N]) noexcept
        requires same_as<Iter, pointer>
        : iterator_view(arr, N)
    {}

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr iterator_view<Iter, ConstIter>::iterator_view(const value_type& other) noexcept
        requires same_as<Iter, pointer>
        : iterator_view(&other, 1ull)
    {}

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr iterator_view<Iter, ConstIter>::iterator_view(array_view<value_type> other) noexcept
        requires same_as<Iter, pointer>
        : iterator_view(other.data(), other.size())
    {}

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr iterator_view<Iter, ConstIter>::operator iterator_view<ConstIter>() noexcept
        requires(!is_const_v<value_type>)
    {
        return iterator_view<const_iterator_type>(m_start, m_end);
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr iterator_view<Iter, ConstIter>::operator contiguous_view_type() noexcept
        requires(contiguous_iterator<Iter> && contiguous_iterator<ConstIter>)
    {
        if constexpr (!is_void_v<contiguous_view_type>)
        {
            return contiguous_view_type(&*m_start, size());
        }
        else
        {
            return contiguous_view_type();
        }
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr iterator_view<Iter, ConstIter>
            iterator_view<Iter, ConstIter>::from_string_length(pointer str, value_type terminator) noexcept
        requires(char_type<value_type> && same_as<Iter, pointer>)
    {
        return iterator_view(str, str + string_length(str, terminator));
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr bool iterator_view<Iter, ConstIter>::operator==(const iterator_view& rhs)
    {
        return m_start == rhs.m_start && m_end == rhs.m_end;
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr bool iterator_view<Iter, ConstIter>::operator!=(const iterator_view& rhs)
    {
        return !(*this == rhs);
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::iterator_type iterator_view<Iter, ConstIter>::begin() noexcept
    {
        return m_start;
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::const_iterator_type iterator_view<Iter, ConstIter>::begin() const noexcept
    {
        return m_start;
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::const_iterator_type iterator_view<Iter, ConstIter>::cbegin() const noexcept
    {
        return m_start;
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::iterator_type iterator_view<Iter, ConstIter>::end() noexcept
    {
        return m_end;
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::const_iterator_type iterator_view<Iter, ConstIter>::end() const noexcept
    {
        return m_end;
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::const_iterator_type iterator_view<Iter, ConstIter>::cend() const noexcept
    {
        return m_end;
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::reverse_iterator_type iterator_view<Iter, ConstIter>::rbegin() noexcept
        requires(reverse_iterable)
    {
        return reverse_iterator(end());
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::const_reverse_iterator_type
            iterator_view<Iter, ConstIter>::rbegin() const noexcept
        requires(reverse_iterable)
    {
        return crbegin();
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::const_reverse_iterator_type
            iterator_view<Iter, ConstIter>::crbegin() const noexcept
        requires(reverse_iterable)
    {
        return const_reverse_iterator_type(cend());
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::reverse_iterator_type iterator_view<Iter, ConstIter>::rend() noexcept
        requires(reverse_iterable)
    {
        return reverse_iterator(begin());
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::const_reverse_iterator_type
            iterator_view<Iter, ConstIter>::rend() const noexcept
        requires(reverse_iterable)
    {
        return crend();
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::const_reverse_iterator_type
            iterator_view<Iter, ConstIter>::crend() const noexcept
        requires(reverse_iterable)
    {
        return const_reverse_iterator_type(cbegin());
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::reference iterator_view<Iter, ConstIter>::front()
    {
        return *m_start;
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::reference iterator_view<Iter, ConstIter>::front() const
    {
        return *m_start;
    }

    namespace internal
    {
        template <weakly_incrementable Iter>
        constexpr Iter find_last_iter(Iter start, Iter end) noexcept
        {
            if constexpr (bidirectional_iterator<Iter>)
            {
                --end;
                return end;
            }
            else
            {
                while (true)
                {
                    Iter nextIter = start;
                    ++nextIter;
                    if (nextIter == end) // peek ahead
                    {
                        return start;
                    }
                    start = nextIter;
                }
            }
        }
    } // namespace internal

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::reference iterator_view<Iter, ConstIter>::back()
    {
        return internal::find_last_iter(m_start, m_end);
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr typename iterator_view<Iter, ConstIter>::reference iterator_view<Iter, ConstIter>::back() const
    {
        return internal::find_last_iter(m_start, m_end);
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr size_type iterator_view<Iter, ConstIter>::size() const noexcept
    {
        return static_cast<size_type>(iterator_diff(m_start, m_end));
    }

    template <weak_input_or_output_iterator Iter, weak_input_or_output_iterator ConstIter>
    constexpr bool iterator_view<Iter, ConstIter>::empty() const noexcept
    {
        return m_start == m_end;
    }
} // namespace rsl
