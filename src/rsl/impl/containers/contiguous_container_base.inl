#include "contiguous_container_base.hpp"
#pragma once

namespace rsl
{
    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::contiguous_container_base()
            noexcept(is_nothrow_constructible_v<mem_rsc>)
    {
        if constexpr (!can_resize)
        {
            mem_rsc::construct(m_size);
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::contiguous_container_base(
            const contiguous_container_base& src) noexcept(copy_construct_container_noexcept)
        : mem_rsc(internal::alloc_and_factory_only_signal, src)
    {
        if (src.m_memorySize == 0ull)
        {
            return;
        }

        reserve(src.m_size);
        m_size = src.m_size;
        // will copy postfix from src if `use_post_fix`
        copy_construct_from_unsafe_impl(0ull, calc_memory_size(m_size), src.get_ptr());
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::contiguous_container_base(
            contiguous_container_base&& src) noexcept(move_construct_container_noexcept)
        : mem_rsc(internal::alloc_and_factory_only_signal, src)
    {
        if (src.is_static_memory())
        {
            mem_rsc::move(calc_memory_size(src.m_size), 0ull, src.get_ptr());
        }
        else
        {
            mem_rsc::set_ptr(src.get_ptr());
        }

        m_size = src.m_size;
        m_memorySize = src.m_memorySize;

        src.m_size = internal::calculate_initial_size<can_resize, use_post_fix, static_capacity>();
        src.m_memorySize = static_capacity;
        src.set_ptr(nullptr);
        src.construct_postfix();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::~contiguous_container_base()
    {
        if constexpr (!can_resize)
        {
            mem_rsc::destroy(m_size);
        }
        else
        {
            if (!is_empty()) [[unlikely]]
            {
                reset();
            }
        }

        if constexpr (can_allocate)
        {
            shrink_to_fit();
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::contiguous_container_base(
            allocator_storage allocator) noexcept
        requires(can_allocate)
        : mem_rsc(allocator)
    {
        if constexpr (!can_resize)
        {
            mem_rsc::construct(m_size);
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::contiguous_container_base(
            const type_erased_factory& factory) noexcept
        requires(Untyped)
        : mem_rsc(factory)
    {
        if constexpr (!can_resize)
        {
            mem_rsc::construct(m_size);
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::contiguous_container_base(
            allocator_storage allocator, const type_erased_factory& factory) noexcept
        requires(can_allocate && Untyped)
        : mem_rsc(allocator, factory)
    {
        if constexpr (!can_resize)
        {
            mem_rsc::construct(m_size);
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::from_value(
                    value_type& src) noexcept
    {
        return from_buffer(&src, 1ull);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <size_type N>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::from_array(
                    const value_type (&arr)[N]) noexcept(copy_construct_noexcept)
    {
        return from_buffer(arr, N);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <size_type N>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::from_array(
                    value_type (&&arr)[N]) noexcept(move_construct_noexcept)
    {
        return move_from_buffer(arr, N);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::from_buffer(
                    const value_type* ptr, const size_type count) noexcept(copy_construct_noexcept)
    {
        contiguous_container_base result;

        if constexpr (can_allocate)
        {
            result.reserve(count);
        }
        else
        {
            rsl_assert_invalid_operation(contiguous_container_base::calc_memory_size(count) <= static_capacity);
        }

        if constexpr (can_resize)
        {
            result.m_size = count;
        }

        result.copy_construct_from_unsafe_impl(0ull, result.m_size, ptr);

        if constexpr (char_type<value_type>)
        {
            if (result.m_size > 0)
            {
                if (*result.get_ptr_at(result.m_size - 1) == static_cast<value_type>('\0'))
                {
                    --result.m_size;
                }
            }
        }

        result.construct_postfix();
        return result;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::move_from_buffer(
                    value_type* ptr, size_type count) noexcept(move_construct_noexcept)
    {
        contiguous_container_base result;

        if constexpr (can_allocate)
        {
            result.reserve(count);
        }
        else
        {
            rsl_assert_invalid_operation(contiguous_container_base::calc_memory_size(count) <= static_capacity);
        }

        if constexpr (can_resize)
        {
            result.m_size = count;
        }

        result.move_construct_from_unsafe_impl(0ull, result.m_size, ptr);
        result.construct_postfix();
        return result;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::from_view(const_view_type src)
                    noexcept(copy_construct_noexcept)
    {
        return from_buffer(src.data(), src.size());
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::move_from_view(view_type src)
                    noexcept(move_construct_noexcept)
    {
        return move_from_buffer(src.data(), src.size());
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <typename ViewIter, typename ViewConstIter>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::from_view(
                    iterator_view<ViewIter, ViewConstIter> src) noexcept(copy_construct_noexcept)
    {
        contiguous_container_base result;
        result.assign(src);
        return result;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <typename ViewIter, typename ViewConstIter>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::move_from_view(
                    iterator_view<ViewIter, ViewConstIter> src) noexcept(move_construct_noexcept)
    {
        contiguous_container_base result;
        result.assign(move_signal{}, src);
        return result;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::from_string_length(
                    const T* str, T terminator) noexcept
        requires char_type<T>
    {
        return from_buffer(str, string_length(str, terminator));
    }

    namespace internal
    {
        template <typename T, variadic_item_type<T> ItemType>
        constexpr size_type variadic_item_size(ItemType&& item) noexcept
        {
            if constexpr (container_like<ItemType> || is_array_v<ItemType>)
            {
                return size(item);
            }
            else
            {
                return 1ull;
            }
        }

        template <typename T, variadic_item_type<T>... ItemTypes>
        constexpr size_type calc_total_variadic_item_size(ItemTypes&&... items) noexcept
        {
            return (variadic_item_size<T>(rsl::forward<ItemTypes>(items)) + ...);
        }
    } // namespace internal

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <variadic_item_type<T>... ItemTypes>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::from_variadic_items(
                    ItemTypes&&... items) noexcept(noexcept_construct_from_all<ItemTypes...>)
    {
        contiguous_container_base result;
        if constexpr (can_allocate)
        {
            result.reserve(internal::calc_total_variadic_item_size<T>(rsl::forward<ItemTypes>(items)...));
        }
        else
        {
            rsl_assert_invalid_operation(
                    contiguous_container_base::calc_memory_size(
                            internal::calc_total_variadic_item_size<T>(rsl::forward<ItemTypes>(items)...)) <= static_capacity);
        }

        if constexpr (can_resize)
        {
            result.m_size = internal::calc_total_variadic_item_size<T>(rsl::forward<ItemTypes>(items)...);
        }

        result.container_construct_items(0ull, rsl::forward<ItemTypes>(items)...);
        result.construct_postfix();
        return result;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::create_reserved(
                    const size_type capacity) noexcept
        requires(can_allocate)
    {
        contiguous_container_base result;
        result.reserve(capacity);

        return result;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <typename... Args>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::create_in_place(
                    const size_type count, Args&&... args) noexcept(construct_noexcept<Args...>)
    {
        contiguous_container_base result;
        result.reserve(count);
        result.m_size = count;
        result.construct(count, 0ull, rsl::forward<Args>(args)...);
        result.construct_postfix();

        return result;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::size() const noexcept
    {
        return m_size;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr bool
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::is_empty() const noexcept
    {
        return m_size == 0;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::capacity() const noexcept
    {
        return calc_max_size();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>&
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::operator=(
                    const contiguous_container_base& src) noexcept(copy_assign_noexcept && copy_construct_noexcept)
    {
        if constexpr (internal::is_static_resource_v<mem_rsc>)
        {
            copy_assign_impl(src.get_ptr(), src.m_size, mem_rsc::m_factory == src.m_factory ? nullptr : &src.m_factory);
        }
        else
        {
            copy_assign_impl(src.get_ptr(), src.m_size, mem_rsc::m_alloc == src.m_alloc ? nullptr : &src.m_alloc);
        }
        return *this;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>&
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::operator=(
                    contiguous_container_base&& src) noexcept
    {
        mem_rsc::set_allocator(src.get_allocator());
        mem_rsc::set_ptr(src.get_ptr());
        m_size = src.m_size;
        m_memorySize = src.m_memorySize;

        src.m_size = internal::calculate_initial_size<can_resize, use_post_fix, static_capacity>();
        src.m_memorySize = static_capacity;
        src.set_ptr(nullptr);
        src.construct_postfix();
        return *this;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <typename... Args>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::resize(
            size_type newSize, Args&&... args) noexcept(construct_noexcept<Args...> && move_construct_noexcept)
        requires(can_resize)
    {
        destroy_postfix();

        if constexpr (can_allocate)
        {
            reserve(newSize);
        }
        else
        {
            rsl_assert_invalid_operation(newSize <= m_memorySize);
        }

        if (newSize > m_size)
        {
            emplace_unsafe_impl(m_size, newSize, forward<Args>(args)...);
        }
        else if (newSize < m_size)
        {
            reset_unsafe_impl(newSize);
        }

        m_size = newSize;

        construct_postfix();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::reserve(size_type newCapacity)
                    noexcept(move_construct_noexcept)
        requires(can_allocate)
    {
        newCapacity = calc_memory_size(newCapacity);

        if (newCapacity < m_memorySize) [[unlikely]]
        {
            return;
        }

        rsl_ensure(resize_capacity_unsafe(newCapacity));
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::reset() noexcept
        requires(can_resize)
    {
        destroy_postfix();
        reset_unsafe_impl();
        m_size = 0ull;
        construct_postfix();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::shrink_to_fit()
            noexcept(move_construct_noexcept)
        requires(can_reallocate)
    {
        if (m_size == 0ull)
        {
            if constexpr (!internal::is_static_resource_v<mem_rsc>)
            {
                mem_rsc::deallocate(m_memorySize);
            }
            return;
        }

        if (maybe_shrink_to_static_storage())
        {
            return;
        }

        rsl_ensure(resize_capacity_unsafe(calc_memory_size(m_size)));
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::push_back(
            const value_type& value) noexcept(copy_construct_noexcept)
        requires(can_resize)
    {
        destroy_postfix();

        rsl_ensure(maybe_grow());
        emplace_unsafe_impl(m_size, m_size + 1, value);
        ++m_size;

        construct_postfix();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::push_back(value_type&& value)
                    noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        destroy_postfix();

        rsl_ensure(maybe_grow());
        emplace_unsafe_impl(m_size, m_size + 1, move(value));
        ++m_size;

        construct_postfix();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <typename... Args>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::value_type&
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::emplace_back(Args&&... args)
                    noexcept(construct_noexcept<Args...> && move_construct_noexcept)
        requires(can_resize)
    {
        destroy_postfix();

        rsl_ensure(maybe_grow());
        emplace_unsafe_impl(m_size, m_size + 1, rsl::forward<Args>(args)...);
        ++m_size;

        construct_postfix();

        return back();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::pop_back() noexcept
        requires(can_resize)
    {
        reduce(1);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::reduce(
            size_type count) noexcept
        requires(can_resize)
    {
        if (count > m_size) [[unlikely]]
        {
            count = m_size;
        }

        destroy_postfix();

        reset_unsafe_impl(m_size - count);
        m_size -= count;

        construct_postfix();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::clear() noexcept
        requires(can_resize)
    {
        destroy_postfix();
        reset_unsafe_impl();
        m_size = 0;
        construct_postfix();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::assign(
            const array_view<const value_type> view) noexcept(copy_construct_noexcept)
        requires(can_resize)
    {
        assign(view.data(), view.size());
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    inline constexpr void rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::assign(
            move_signal, array_view<value_type> view) noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        clear();
        insert(0, move_signal{}, view.begin(), view.end());
    }


    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <typename ViewIter, typename ViewConstIter>
    inline constexpr void rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::assign(
            const iterator_view<ViewIter, ViewConstIter> view) noexcept(copy_construct_noexcept)
        requires(can_resize)
    {
        assign(view.begin(), view.end());
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <typename ViewIter, typename ViewConstIter>
    inline constexpr void rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::assign(
            move_signal, iterator_view<ViewIter, ViewConstIter> view) noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        assign(move_signal{}, view.begin(), view.end());
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::assign(
            const size_type count, const value_type& value) noexcept(copy_construct_noexcept)
        requires(can_resize)
    {
        clear();
        insert(0, count, value);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <input_iterator InputIt>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::assign(
            InputIt first, InputIt last)
        requires(can_resize)
    {
        clear();
        insert(0, first, last);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <input_iterator InputIt>
    inline constexpr void rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::assign(
            move_signal, InputIt first, InputIt last)
        requires(can_resize)
    {
        clear();
        insert(0, move_signal{}, first, last);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::assign(
            const value_type* ptr, const size_type count) noexcept(copy_construct_noexcept)
        requires(can_resize)
    {
        clear();
        insert(0, ptr, count);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <size_type N>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::assign(
            const value_type (&src)[N])
        requires(can_resize || (N == static_capacity))
    {
        clear();
        insert<N>(0, src);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <size_type N>
    constexpr void
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::assign(value_type (&&src)[N])
        requires(can_resize || (N == static_capacity))
    {
        clear();
        insert<N>(0, rsl::move(src));
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::assign(
            const array_view<const value_view_alternative> view) noexcept(copy_construct_noexcept)
        requires(can_resize && has_value_view_alternative)
    {
        assign(view.data(), view.size());
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::assign(
            const value_view_alternative* ptr, size_type count) noexcept(copy_construct_noexcept)
        requires(can_resize && has_value_view_alternative)
    {
        clear();
        insert(0, ptr, count);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <size_type N>
    inline constexpr void rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::assign(
            const value_view_alternative (&src)[N]) noexcept(copy_construct_noexcept)
        requires((can_resize || (N == static_capacity)) && has_value_view_alternative)
    {
        clear();
        insert<N>(0, src);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::iterator_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::iterator_at(
                    size_type i) noexcept
    {
        return begin() + i;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::const_iterator_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::iterator_at(
                    size_type i) const noexcept
    {
        return begin() + i;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::append(
            array_view<const value_type> other) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize)
    {
        return insert(m_size, other);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::append(
            move_signal, array_view<value_type> other) noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        return insert(m_size, move_signal{}, other);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::append(const value_type& value)
                    noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize)
    {
        return insert(m_size, value);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::append(value_type&& value)
                    noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        return insert(m_size, rsl::move(value));
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::append(
            const size_type count, const value_type& value) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize)
    {
        return insert(m_size, count, value);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <input_iterator InputIt>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::append(
            InputIt first, InputIt last) noexcept(move_construct_noexcept && construct_noexcept<iter_read_t<InputIt>>)
        requires(can_resize)
    {
        return insert(m_size, first, last);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::append(
            const value_type* ptr, const size_type count) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize)
    {
        return insert(m_size, ptr, count);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <size_type N>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::append(
            const value_type (&src)[N]) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize)
    {
        return insert(m_size, src);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <size_type N>
    constexpr size_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::append(value_type (&&src)[N])
                    noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        return insert(m_size, rsl::move(src));
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::append(
            array_view<const value_view_alternative> other) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize && has_value_view_alternative)
    {
        return insert(m_size, other);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    inline constexpr size_type rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::append(
            value_view_alternative value) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize && has_value_view_alternative)
    {
        return insert(m_size, value);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    inline constexpr size_type rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::append(
            size_type count, value_view_alternative value) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize && has_value_view_alternative)
    {
        return insert(m_size, count, value);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    inline constexpr size_type rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::append(
            const value_view_alternative* ptr, size_type count) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize && has_value_view_alternative)
    {
        return insert(m_size, ptr, count);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <size_type N>
    inline constexpr size_type rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::append(
            const value_view_alternative (&src)[N]) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize && has_value_view_alternative)
    {
        return insert(m_size, src);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::insert(
            size_type pos, array_view<const value_type> other) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize)
    {
        const size_type count = other.size();
        split_reserve(pos, count);

        copy_construct_from_unsafe_impl(pos, pos + count, other.begin());

        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::insert(
            size_type pos, move_signal, array_view<value_type> other) noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        const size_type count = other.size();
        split_reserve(pos, count);

        move_construct_from_unsafe_impl(pos, pos + count, other.begin());

        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::insert(
            size_type pos, const value_type& value) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize)
    {
        split_reserve(pos, 1);
        mem_rsc::construct(1, pos, value);
        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::insert(
            size_type pos, value_type&& value) noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        split_reserve(pos, 1);
        mem_rsc::construct(1, pos, move(value));
        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::insert(
            size_type pos, size_type count, const value_type& value) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize)
    {
        split_reserve(pos, count);
        mem_rsc::construct(count, pos, value);
        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <input_iterator InputIt>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::insert(
            size_type pos, InputIt first, InputIt last) noexcept(move_construct_noexcept && construct_noexcept<iter_read_t<InputIt>>)
        requires(can_resize)
    {
        const size_type count = narrowing_cast<size_type>(iterator_diff(first, last));
        split_reserve(pos, count);

        copy_construct_from_unsafe_impl(pos, pos + count, first);

        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <input_iterator InputIt>
    inline constexpr size_type rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::insert(
            size_type pos, move_signal, InputIt first, InputIt last)
            noexcept(move_construct_noexcept && construct_noexcept<iter_read_t<InputIt>>)
        requires(can_resize)
    {
        const size_type count = narrowing_cast<size_type>(iterator_diff(first, last));
        split_reserve(pos, count);

        move_construct_from_unsafe_impl(pos, pos + count, first);

        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::insert(
            size_type pos, const value_type* ptr, const size_type count) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize)
    {
        split_reserve(pos, count);

        copy_construct_from_unsafe_impl(pos, pos + count, ptr);

        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <size_type N>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::insert(
            size_type pos, const value_type (&src)[N]) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize)
    {
        if constexpr (is_char_v<value_type>)
        {
            const size_type stringSize = src[N - 1ull] == '\0' ? N - 1ull : N;
            split_reserve(pos, stringSize);

            copy_construct_from_unsafe_impl(pos, pos + stringSize, src);
        }
        else
        {
            split_reserve(pos, N);

            copy_construct_from_unsafe_impl(pos, pos + N, src);
        }

        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <size_type N>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::insert(
            size_type pos, value_type (&&src)[N]) noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        if constexpr (is_char_v<value_type>)
        {
            const size_type stringSize = src[N - 1ull] == '\0' ? N - 1ull : N;
            split_reserve(pos, stringSize);

            move_construct_from_unsafe_impl(pos, pos + stringSize, src);
        }
        else
        {
            split_reserve(pos, N);

            move_construct_from_unsafe_impl(pos, pos + N, src);
        }

        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::insert(
            size_type pos, array_view<const value_view_alternative> other) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize && has_value_view_alternative)
    {
        const size_type count = other.size();
        split_reserve(pos, count);

        copy_construct_from_unsafe_impl(pos, pos + count, other.begin());

        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    inline constexpr size_type rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::insert(
            size_type pos, value_view_alternative value) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize && has_value_view_alternative)
    {
        split_reserve(pos, 1);
        mem_rsc::construct(1, pos, value);
        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    inline constexpr size_type rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::insert(
            size_type pos, size_type count, value_view_alternative value) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize && has_value_view_alternative)
    {
        split_reserve(pos, count);
        mem_rsc::construct(count, pos, value);
        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    inline constexpr size_type rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::insert(
            size_type pos, const value_view_alternative* ptr, size_type count)
            noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize && has_value_view_alternative)
    {
        split_reserve(pos, count);

        copy_construct_from_unsafe_impl(pos, pos + count, ptr);

        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <size_type N>
    inline constexpr size_type rsl::contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::insert(
            size_type pos, const value_view_alternative (&src)[N]) noexcept(move_construct_noexcept && copy_construct_noexcept)
        requires(can_resize && has_value_view_alternative)
    {
        split_reserve(pos, N);

        copy_construct_from_unsafe_impl(pos, pos + N, src);

        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::erase_swap(const size_type pos)
                    noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        rsl_assert_out_of_range(pos < m_size);

        destroy_postfix();

        erase_swap_unsafe_impl(pos);
        --m_size;

        construct_postfix();

        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::erase_swap(
            const_view_type view) noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        rsl_assert_ptr_out_of_range(view.data(), mem_rsc::get_ptr(), mem_rsc::get_ptr() + m_size);
        rsl_assert_ptr_out_of_range(view.data() + view.size(), mem_rsc::get_ptr(), mem_rsc::get_ptr() + m_size);

        size_type beginIndex = view.data() - mem_rsc::get_ptr();
        return erase_swap(beginIndex, view.size());
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::erase_swap(
            const size_type pos, size_type count) noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        rsl_assert_out_of_range(pos < m_size);
        if (pos + count > m_size) [[unlikely]]
        {
            count = m_size - pos;
        }

        destroy_postfix();

        mem_rsc::destroy(count, pos);

        for (size_type i = 0ull; i < count; ++i)
        {
            mem_rsc::construct(1ull, i + pos, move(*get_ptr_at(m_size - (i + 1ull))));
        }

        m_size -= count;

        construct_postfix();

        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <typename Comp>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::erase_swap(
            const Comp& comparable) noexcept(move_construct_noexcept)
        requires equality_comparable_with<Comp, T> && can_resize
    {
        return erase_swap([&](const_iterator_type iter) { return (*iter) == comparable; });
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <typename Func>
    constexpr size_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::erase_swap(Func&& comparer)
                    noexcept(move_construct_noexcept)
        requires invocable<Func, bool(ConstIter)> && can_resize
    {
        size_type newSize = m_size;
        for (size_type i = m_size; i != 0ull; --i)
        {
            if (comparer(iterator_at(i - 1ull))) [[unlikely]]
            {
                erase_swap_unsafe_impl(i - 1ull);
                --newSize;
            }
        }

        const size_type erasureCount = m_size - newSize;

        if (newSize != m_size)
        {
            destroy_postfix();
            m_size = newSize;
            construct_postfix();
        }

        return erasureCount;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::erase_shift(size_type pos)
                    noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        rsl_assert_out_of_range(pos < m_size);

        mem_rsc::destroy(1ull, pos);
        destroy_postfix();
        move_shift_elements_unsafe(pos + 1ull, m_size, -1ll);
        --m_size;

        construct_postfix();

        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::erase_shift(
            const_view_type view) noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        rsl_assert_ptr_out_of_range(view.data(), mem_rsc::get_ptr(), mem_rsc::get_ptr() + m_size);
        rsl_assert_ptr_out_of_range(view.data() + view.size(), mem_rsc::get_ptr(), mem_rsc::get_ptr() + m_size);

        size_type beginIndex = view.data() - mem_rsc::get_ptr();
        return erase_shift(beginIndex, view.size());
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::erase_shift(
            const size_type pos, size_type count) noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        rsl_assert_out_of_range(pos < m_size);
        size_type last = pos + count;
        if (last > m_size) [[unlikely]]
        {
            last = m_size;
            count = last - pos;
        }

        mem_rsc::destroy(count, pos);
        destroy_postfix();

        move_shift_elements_unsafe(last, m_size, -static_cast<diff_type>(count));
        m_size -= count;

        construct_postfix();
        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <typename Comp>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::erase_shift(
            const Comp& comparable) noexcept(move_construct_noexcept)
        requires equality_comparable_with<Comp, T> && can_resize
    {
        return erase_shift([&](const_iterator_type iter) { return (*iter) == comparable; });
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <typename Func>
    constexpr size_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::erase_shift(Func&& comparer)
                    noexcept(move_construct_noexcept)
        requires invocable<Func, bool(ConstIter)> && can_resize
    {
        size_type eraseLocation = npos;
        diff_type shift = -1ll;

        size_type newSize = m_size;
        for (size_type i = 0ull; i < m_size; ++i)
        {
            if (comparer(iterator_at(i))) [[unlikely]]
            {
                if (eraseLocation != npos) [[likely]]
                {
                    mem_rsc::destroy(1ull, eraseLocation);
                    move_shift_elements_unsafe(eraseLocation + 1ull, i, shift);
                    --newSize;
                    shift -= 1ll;
                }

                eraseLocation = i;
            }
        }

        if (eraseLocation != npos) [[likely]]
        {
            mem_rsc::destroy(1ull, eraseLocation);
            move_shift_elements_unsafe(eraseLocation + 1ull, newSize, shift);
            --newSize;
        }

        const size_type erasureCount = m_size - newSize;
        if (newSize != m_size) [[likely]]
        {
            destroy_postfix();
            m_size = newSize;
            construct_postfix();
        }

        return erasureCount;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::replace(
            const size_type pos, size_type count, const_view_type replacement)
            noexcept(move_construct_noexcept && copy_construct_noexcept)
    {
        rsl_assert_out_of_range(pos < m_size);
        size_type last = pos + count;
        if (last > m_size) [[unlikely]]
        {
            last = m_size;
            count = last - pos;
        }

        destroy_postfix();

        mem_rsc::destroy(count, pos);
        const diff_type shift = static_cast<diff_type>(replacement.size()) - count;
        split_reserve(last, shift);
        m_size += shift;
        mem_rsc::copy(replacement.size(), pos, replacement.data());

        construct_postfix();

        return pos;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::value_type&
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::at(const size_type i) noexcept
    {
        rsl_assert_out_of_range(i < m_size);
        return *get_ptr_at(i);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr const typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::value_type&
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::at(
                    const size_type i) const noexcept
    {
        rsl_assert_out_of_range(i < m_size);
        return *get_ptr_at(i);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::value_type&
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::operator[](
                    const size_type i) noexcept
    {
        return at(i);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr const typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::value_type&
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::operator[](
                    const size_type i) const noexcept
    {
        return at(i);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr T* contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::data() noexcept
    {
        return mem_rsc::get_ptr();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr const T*
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::data() const noexcept
    {
        return mem_rsc::get_ptr();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::view_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::view() noexcept
    {
        return view_type::from_buffer(mem_rsc::get_ptr(), m_size);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::const_view_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::view() const noexcept
    {
        return const_view_type::from_buffer(mem_rsc::get_ptr(), m_size);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::operator view_type() noexcept
    {
        return view();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::operator const_view_type()
            const noexcept
    {
        return view();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::view_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::subview(
                    size_type offset, diff_type count) noexcept
    {
        return view().subview(offset, count);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::const_view_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::subview(
                    size_type offset, diff_type count) const noexcept
    {
        return view().subview(offset, count);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::value_type&
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::front() noexcept
    {
        return at(0);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr const typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::value_type&
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::front() const noexcept
    {
        return at(0);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::value_type&
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::back() noexcept
    {
        return at(m_size - 1);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr const typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::value_type&
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::back() const noexcept
    {
        return at(m_size - 1);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::iterator_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::begin() noexcept
    {
        return contiguous_container_base::iterator_type(mem_rsc::m_ptr);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::const_iterator_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::begin() const noexcept
    {
        return cbegin();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::const_iterator_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::cbegin() const noexcept
    {
        return const_iterator_type(mem_rsc::get_ptr());
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::iterator_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::end() noexcept
    {
        return iterator_type(mem_rsc::get_ptr() + m_size);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::const_iterator_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::end() const noexcept
    {
        return cend();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::const_iterator_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::cend() const noexcept
    {
        return const_iterator_type(mem_rsc::get_ptr() + m_size);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr
            typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::reverse_iterator_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::rbegin() noexcept
    {
        return reverse_iterator_type(end());
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::
            const_reverse_iterator_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::rbegin() const noexcept
    {
        return crbegin();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::
            const_reverse_iterator_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::crbegin() const noexcept
    {
        return const_reverse_iterator_type(cend());
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr
            typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::reverse_iterator_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::rend() noexcept
    {
        return reverse_iterator_type(begin());
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::
            const_reverse_iterator_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::rend() const noexcept
    {
        return crend();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr typename contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::
            const_reverse_iterator_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::crend() const noexcept
    {
        return const_reverse_iterator_type(cbegin());
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr bool contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::
            maybe_shrink_to_static_storage() noexcept(move_construct_noexcept)
        requires(can_allocate)
    {
        if constexpr (internal::is_hybrid_resource_v<mem_rsc>)
        {
            const size_type footprint = calc_memory_size(m_size);

            if (footprint > static_capacity)
            {
                return false;
            }

            if (mem_rsc::is_static_memory()) [[unlikely]]
            {
                return true;
            }

            mem_rsc::move_to_static_memory_and_deallocate(footprint, m_memorySize);
            m_memorySize = static_capacity;

            return true;
        }
        else
        {
            return false;
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr bool contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::maybe_grow()
            noexcept(move_construct_noexcept)
    {
        if constexpr (can_allocate)
        {
            if constexpr (internal::is_dynamic_resource_v<mem_rsc>)
            {
                if (m_memorySize == 0) [[unlikely]]
                {
                    return resize_capacity_unsafe(calc_memory_size(1));
                }
            }

            if (m_size == calc_max_size()) [[unlikely]]
            {
                return resize_capacity_unsafe(multiply_ratio<growth_ratio>(m_memorySize));
            }

            return true;
        }
        else
        {
            return m_size != calc_max_size();
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr bool contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::resize_capacity_unsafe(
            const size_type newCapacity) noexcept(move_construct_noexcept)
        requires(can_allocate)
    {
        const size_type oldCapacity = m_memorySize;
        if constexpr (internal::is_dynamic_resource_v<mem_rsc>)
        {
            if (m_memorySize == 0) [[unlikely]]
            {
                rsl_assert_invalid_object(!mem_rsc::get_ptr());
                rsl_assert_invalid_object(m_size == 0ull);

                mem_rsc::allocate(newCapacity);

                if (mem_rsc::get_ptr() == nullptr) [[unlikely]]
                {
                    m_memorySize = 0ull;
                    return false;
                }

                m_memorySize = newCapacity;
                construct_postfix();
                return true;
            }
        }

        if constexpr (internal::is_hybrid_resource_v<mem_rsc>)
        {
            if (newCapacity <= static_capacity) [[unlikely]]
            {
                maybe_shrink_to_static_storage();
                return true;
            }
        }

        if constexpr (can_reallocate)
        {
            return false;
        }

        if constexpr (is_trivially_copyable_v<T>)
        {
            mem_rsc::reallocate(oldCapacity, newCapacity);

            if (mem_rsc::get_ptr() == nullptr) [[unlikely]]
            {
                m_memorySize = 0ull;
                return false;
            }
        }
        else
        {
            T* newMem = mem_rsc::m_alloc.allocate(newCapacity);
            if (!newMem) [[unlikely]]
            {
                m_memorySize = 0ull;
                mem_rsc::destroy(m_size);
                mem_rsc::set_ptr(nullptr);
                return false;
            }

            const size_type footprint = calc_memory_size(m_size);
            mem_rsc::m_alloc.move(newMem, mem_rsc::get_ptr(), footprint);
            mem_rsc::destroy(footprint);
            mem_rsc::deallocate(oldCapacity);
            mem_rsc::set_ptr(newMem);
        }

        m_memorySize = newCapacity;
        return true;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::copy_assign_impl(
            const value_type* src, size_type srcSize, const void* allocOrFactory)
            noexcept(copy_assign_noexcept && copy_construct_noexcept)
    {
        if constexpr (!can_resize)
        {
            rsl_assert_invalid_operation(srcSize != m_size);
        }

        destroy_postfix();

        if constexpr (can_allocate)
        {
            const size_type srcFootprint = calc_memory_size(srcSize);
            if (srcFootprint > m_memorySize || allocOrFactory != nullptr)
            {
                if (mem_rsc::get_ptr()) [[likely]]
                {
                    reset_unsafe_impl();
                    mem_rsc::deallocate(m_memorySize);

                    m_memorySize = 0;
                    m_size = 0;
                }

                rsl_assert_level_3(m_size == 0);
                rsl_assert_level_3(m_memorySize == 0);

                if (allocOrFactory)
                {
                    mem_rsc::m_alloc = *static_cast<const mem_rsc::typed_alloc_type*>(allocOrFactory);
                }

                rsl_ensure(resize_capacity_unsafe(srcFootprint));
            }
        }
        else
        {
            if (allocOrFactory)
            {
                mem_rsc::m_factory = *static_cast<mem_rsc::factory_storage_type*>(allocOrFactory);
            }

            const size_type maxSize = calc_max_size();
            if (srcSize > maxSize)
            {
                srcSize = maxSize;
            }
        }

        if (m_size > srcSize)
        {
            reset_unsafe_impl(srcSize);
        }

        copy_construct_from_unsafe_impl(0ull, srcSize, src);
        m_size = srcSize;

        shrink_to_postfix();
        construct_postfix();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::move_data_assign_impl(
            const value_type* src, size_type srcSize) noexcept(move_assign_noexcept && move_construct_noexcept)
    {
        if constexpr (!can_resize)
        {
            rsl_assert_invalid_operation(srcSize != m_size);
        }

        destroy_postfix();

        if constexpr (can_allocate)
        {
            const size_type srcFootprint = calc_memory_size(srcSize);
            if (srcFootprint > m_memorySize)
            {
                if (mem_rsc::get_ptr()) [[likely]]
                {
                    reset_unsafe_impl();
                    mem_rsc::deallocate(m_memorySize);

                    m_memorySize = 0;
                    m_size = 0;
                }

                rsl_assert_level_3(m_size == 0);
                rsl_assert_level_3(m_memorySize == 0);

                rsl_ensure(resize_capacity_unsafe(srcFootprint));
            }
        }
        else
        {
            const size_type maxSize = calc_max_size();
            if (srcSize > maxSize)
            {
                srcSize = maxSize;
            }
        }

        if (m_size > srcSize)
        {
            reset_unsafe_impl(srcSize);
            m_size = srcSize;
        }

        if (m_size > 0)
        {
            move_assign_from_unsafe_impl(0, m_size, src);
        }

        if (m_size < srcSize)
        {
            move_construct_from_unsafe_impl(m_size, srcSize, src + m_size);
            m_size = srcSize;
        }

        if constexpr (char_type<value_type>)
        {
            if (m_size > 0)
            {
                if (*get_ptr_at(m_size - 1) == static_cast<value_type>('\0'))
                {
                    --m_size;
                }
            }
        }

        construct_postfix();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::split_reserve(
            size_type pos, diff_type offset) noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        if (pos > m_size)
        {
            pos = m_size;
        }

        rsl_assert_invalid_operation_frequent(static_cast<diff_type>(pos) + offset >= 0ll);

        const size_type newSize = m_size + offset;
        const size_type newFootprint = calc_memory_size(newSize);

        if constexpr (can_allocate)
        {
            if (m_memorySize == 0) [[unlikely]]
            {
                rsl_ensure(resize_capacity_unsafe(newFootprint));
                m_size = newSize;
                return;
            }
            else
            {
                destroy_postfix();

                if (newFootprint > m_memorySize)
                {
                    // offset is always positive here.

                    if constexpr (is_trivially_copyable_v<T>)
                    {
                        mem_rsc::reallocate(m_memorySize, newFootprint);
                        move_shift_elements_unsafe(pos, m_size, offset);
                    }
                    else
                    {
                        T* newMem = mem_rsc::m_alloc.allocate(newFootprint);
                        if (newMem) [[likely]]
                        {
                            mem_rsc::m_alloc.move(newMem, mem_rsc::get_ptr(), pos);
                            mem_rsc::m_alloc.move(newMem + pos + offset, get_ptr_at(pos), m_size - pos);
                        }

                        mem_rsc::deallocate(m_memorySize);
                        mem_rsc::set_ptr(newMem);
                    }

                    m_memorySize = newFootprint;
                }
                else
                {
                    move_shift_elements_unsafe(pos, m_size, offset);
                }
            }
        }
        else
        {
            rsl_assert_invalid_operation(newFootprint <= m_memorySize);
            destroy_postfix();
            move_shift_elements_unsafe(pos, m_size, offset);
        }

        m_size = newSize;

        construct_postfix();
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::erase_swap_unsafe_impl(
            size_type pos) noexcept(move_construct_noexcept)
        requires(can_resize)
    {
        mem_rsc::destroy(1, pos);

        const size_type lastIndex = m_size - 1ull;
        if (pos != lastIndex) [[likely]]
        {
            mem_rsc::construct(1, pos, rsl::move(*get_ptr_at(lastIndex)));
            mem_rsc::destroy(1, lastIndex);
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <input_iterator InputIt>
    constexpr void
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::copy_assign_from_unsafe_impl(
                    const size_type offset, const size_type end, InputIt srcIter) noexcept(copy_assign_noexcept)
    {
        for (auto to = mem_rsc::get_ptr() + offset; to != mem_rsc::get_ptr() + end; ++to, ++srcIter)
        {
            *to = *srcIter;
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <input_iterator InputIt>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::
            copy_construct_from_unsafe_impl(const size_type offset, const size_type end, InputIt srcIter)
                    noexcept(copy_construct_noexcept)
    {
        if constexpr (is_pointer_v<InputIt> && !is_same_v<value_view_alternative, remove_const_t<remove_pointer_t<InputIt>>>)
        {
            mem_rsc::copy(end - offset, offset, srcIter);
        }
        else
        {
            for (size_type i = offset; i != end; ++i, ++srcIter)
            {
                mem_rsc::construct(1, i, *srcIter);
            }
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <movable_input_iterator InputIt>
    constexpr void
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::move_assign_from_unsafe_impl(
                    const size_type offset, const size_type end, InputIt srcIter) noexcept(move_assign_noexcept)
    {
        for (auto to = mem_rsc::get_ptr() + offset; to != mem_rsc::get_ptr() + end; ++to, ++srcIter)
        {
            *to = move(*srcIter);
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <movable_input_iterator InputIt>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::
            move_construct_from_unsafe_impl(const size_type offset, const size_type end, InputIt srcIter)
                    noexcept(move_construct_noexcept)
    {
        if constexpr (is_pointer_v<InputIt> && !is_same_v<value_view_alternative, remove_const_t<remove_pointer_t<InputIt>>>)
        {
            mem_rsc::move(end - offset, offset, srcIter);
        }
        else
        {
            for (size_type i = offset; i != end; ++i, ++srcIter)
            {
                mem_rsc::construct(1, i, move(*srcIter));
            }
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <typename Type, typename... Types>
    void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::container_construct_items(
            const size_type offset, Type&& arg, Types&&... args) noexcept(noexcept_construct_from_all<Type, Types...>)
    {
        if constexpr (container_like<Type> || is_array_v<Type>)
        {
            size_type i = 0;
            for (auto& item : arg)
            {
                if constexpr (is_rvalue_reference_v<Type>)
                {
                    mem_rsc::construct(1ull, offset + i, rsl::move(item));
                }
                else
                {
                    mem_rsc::construct(1ull, offset + i, item);
                }
                ++i;
            }
        }
        else
        {
            mem_rsc::construct(1ull, offset, rsl::forward<Type>(arg));
        }

        if constexpr (sizeof...(Types) != 0)
        {
            container_construct_items(offset + internal::variadic_item_size<value_type>(arg), rsl::forward<Types>(args)...);
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    template <typename... Args>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::emplace_unsafe_impl(
            const size_type offset, const size_type end, Args&&... args) noexcept(construct_noexcept<Args...>)
    {
        mem_rsc::construct(end - offset, offset, rsl::forward<Args>(args)...);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::reset_unsafe_impl(
            const size_type offset, size_type end) noexcept
    {
        if (end > m_size) [[unlikely]]
        {
            end = m_size;
        }

        mem_rsc::destroy(end - offset, offset);
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::move_shift_elements_unsafe(
                    const size_type offset, const size_type end, const diff_type shift) noexcept(move_construct_noexcept)
    {
        if (shift > 0ll)
        {
            for (size_type i = end; i != offset; --i)
            {
                size_type index = i - 1ull;
                mem_rsc::construct(1ull, static_cast<size_type>(index + shift), move(*get_ptr_at(index)));
                mem_rsc::destroy(1ull, index);
            }
        }
        else
        {
            for (size_type i = offset; i != end; ++i)
            {
                mem_rsc::construct(1ull, static_cast<size_type>(i + shift), move(*get_ptr_at(i)));
                mem_rsc::destroy(1ull, i);
            }
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr T* contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::get_ptr_at(
            const size_type i) noexcept
    {
        return mem_rsc::get_ptr() + i;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr const T* contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::get_ptr_at(
            const size_type i) const noexcept
    {
        return mem_rsc::get_ptr() + i;
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::shrink_to_postfix() noexcept
    {
        if constexpr (use_post_fix)
        {
            if (m_size > 0) [[likely]]
            {
                const size_type oldSize = m_size;
                while (*get_ptr_at(m_size - 1) == value_type{})
                {
                    --m_size;
                    if (m_size == 0) [[unlikely]]
                    {
                        break;
                    }
                }

                if (oldSize != m_size)
                {
                    mem_rsc::destroy(oldSize - m_size, m_size);
                }
            }
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::construct_postfix()
            noexcept(construct_noexcept<>)
    {
        if constexpr (use_post_fix)
        {
            if (m_memorySize > 0ull) [[likely]]
            {
                mem_rsc::construct(1ull, m_size);
            }
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr void
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::destroy_postfix() noexcept
    {
        if constexpr (use_post_fix)
        {
            if (m_memorySize > 0ull) [[likely]]
            {
                mem_rsc::destroy(1ull, m_size);
            }
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type
            contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::calc_max_size() const noexcept
    {
        if constexpr (use_post_fix)
        {
            return m_memorySize == 0ull ? 0ull : m_memorySize - 1ull;
        }
        else
        {
            return m_memorySize;
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr size_type contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>::calc_memory_size(
            const size_type itemCount) noexcept
    {
        if constexpr (use_post_fix)
        {
            return itemCount + 1ull;
        }
        else
        {
            return itemCount;
        }
    }

    template <
            typename T,
            contiguous_iterator Iter,
            contiguous_iterator ConstIter,
            typename ContiguousContainerInfo,
            bool Untyped,
            size_type Alignment>
    constexpr bool operator==(
            const contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>& lhs,
            const contiguous_container_base<T, Iter, ConstIter, ContiguousContainerInfo, Untyped, Alignment>& rhs) noexcept
    {
        if (lhs.size() != rhs.size())
        {
            return false;
        }

        for (size_type i = 0; i < lhs.size(); ++i)
        {
            if (lhs.at(i) != rhs.at(i))
            {
                return false;
            }
        }

        return true;
    }
} // namespace rsl
