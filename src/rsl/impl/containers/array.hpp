#pragma once

#include "../rsl_core.hpp"

#include "contiguous_container_base.hpp"

namespace rsl
{
    template <
            typename T,
            size_type StaticCapacity = 0ull,
            bool CanResize = true,
            bool CanAllocate = true,
            bool CanReallocate = CanAllocate>
    class basic_dynamic_array :
        public contiguous_container_base<
                T,
                T*,
                const T*,
                contiguous_container_info<false, StaticCapacity, CanResize, CanAllocate, CanReallocate>>
    {
    public:
        using container_base = contiguous_container_base<
                T,
                T*,
                const T*,
                contiguous_container_info<false, StaticCapacity, CanResize, CanAllocate, CanReallocate>>;
        using mem_rsc = typename container_base::mem_rsc;
        using value_type = T;
        using iterator_type = typename container_base::iterator_type;
        using const_iterator_type = typename container_base::const_iterator_type;
        using reverse_iterator_type = typename container_base::reverse_iterator_type;
        using const_reverse_iterator_type = typename container_base::const_reverse_iterator_type;
        using view_type = typename container_base::view_type;
        using const_view_type = typename container_base::const_view_type;

        using contiguous_container_base<T, T*, const T*, contiguous_container_info<false, StaticCapacity, CanResize, CanAllocate, CanReallocate>>::
                contiguous_container_base;

        [[rythe_always_inline]] constexpr basic_dynamic_array(const container_base& src)
                noexcept(container_base::copy_construct_container_noexcept);
        [[rythe_always_inline]] constexpr basic_dynamic_array(container_base&& src)
                noexcept(container_base::move_construct_container_noexcept);

        using container_base::operator view_type;
        using container_base::operator const_view_type;

        using container_base::operator[];
        using container_base::operator=;
    };

    template <typename T>
    using dynamic_array = basic_dynamic_array<T>;

    template <typename T, size_type StaticCapacity>
    using hybrid_array = basic_dynamic_array<T, StaticCapacity>;

    template <typename T, size_type StaticCapacity>
    using static_array = basic_dynamic_array<T, StaticCapacity, true, false>;

    template <typename T, size_type StaticCapacity>
    using array = basic_dynamic_array<T, StaticCapacity, false, false>;

    template<typename T>
    using bounded_dynamic_array = basic_dynamic_array<T, 0ull, true, false>;

    
    template <typename T, typename BlockType>
    struct block_array_iterator
    {
    public:
        using reference_type = T&;
        using value_type = T;
        using difference_type = diff_type;

        [[nodiscard]] [[rythe_always_inline]] constexpr reference_type operator*() const noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const T* operator->() const noexcept;
        [[rythe_always_inline]] constexpr block_array_iterator& operator++() noexcept;
        [[rythe_always_inline]] constexpr void operator++(int) noexcept;
        [[rythe_always_inline]] constexpr block_array_iterator operator++(int) noexcept;
        [[rythe_always_inline]] constexpr block_array_iterator& operator--() noexcept;
        [[rythe_always_inline]] constexpr block_array_iterator operator--(int) noexcept;
        [[rythe_always_inline]] constexpr block_array_iterator& operator+=(const difference_type offset) noexcept;
        [[rythe_always_inline]] constexpr block_array_iterator& operator-=(const difference_type offset) noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr reference_type operator[](const difference_type idx) const noexcept;
        template <sentinel_for<T*> Sent>
        [[nodiscard]] [[rythe_always_inline]] constexpr bool operator==(const Sent& sentinel) const noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr bool operator<(const block_array_iterator& rhs) const noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr bool operator>(const block_array_iterator& rhs) const noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr bool operator<=(const block_array_iterator& rhs) const noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr bool operator>=(const block_array_iterator& rhs) const noexcept;
        template <distinct_from<block_array_iterator> Other>
            requires totally_ordered_with<T*, Other>
        [[nodiscard]] [[rythe_always_inline]] constexpr bool operator<(const Other& rhs) const noexcept;
        template <distinct_from<block_array_iterator> Other>
            requires totally_ordered_with<T*, Other>
        [[nodiscard]] [[rythe_always_inline]] constexpr bool operator>(const Other& rhs) const noexcept;
        template <distinct_from<block_array_iterator> Other>
            requires totally_ordered_with<T*, Other>
        [[nodiscard]] [[rythe_always_inline]] constexpr bool operator<=(const Other& rhs) const noexcept;
        template <distinct_from<block_array_iterator> Other>
            requires totally_ordered_with<T*, Other>
        [[nodiscard]] [[rythe_always_inline]] constexpr bool operator>=(const Other& rhs) const noexcept;

        [[nodiscard]] [[rythe_always_inline]] friend constexpr block_array_iterator
                operator+(const block_array_iterator& iter, const difference_type offset) noexcept;

        [[nodiscard]] [[rythe_always_inline]] friend constexpr block_array_iterator
                operator+(const difference_type offset, const block_array_iterator& iter) noexcept;

        [[nodiscard]] [[rythe_always_inline]] friend constexpr block_array_iterator
                operator-(const block_array_iterator& iter, const difference_type offset) noexcept;

    private:
        BlockType* m_blockIter;
        T* m_itemIter;
    };

    template<typename T, size_type BlockSize = 512ull, size_type StaticBlockCount = 0ull>
    class basic_block_array
    {
    public:
        using value_type = T;
        using block_type = bounded_dynamic_array<T>;
        using iterator_type = block_array_iterator<T, block_type>;
        using const_iterator_type = const_iterator<iterator_type>;
        using reverse_iterator_type = reverse_iterator<iterator_type>;
        using const_reverse_iterator_type = reverse_iterator<const_iterator_type>;
        using view_type = iterator_view<iterator_type>;
        using const_view_type = iterator_view<const_iterator_type>;

        constexpr static size_type block_size = BlockSize;

        constexpr static bool use_post_fix = false;
        constexpr static size_type static_capacity = StaticBlockCount * BlockSize;
        constexpr static bool can_allocate = true;
        constexpr static bool can_reallocate = true;
        constexpr static bool can_resize = true;

        constexpr static bool view_hash_identical = true;

    protected:
        using block_storage_type = hybrid_array<bounded_dynamic_array<T>, StaticBlockCount>;

        constexpr static bool has_value_view_alternative = !is_void_v<typename internal::value_view_alternative<T>::type>;
        using value_view_alternative = optional_param_t<typename internal::value_view_alternative<T>::type>;

        constexpr static bool copy_assign_noexcept = is_nothrow_copy_assignable_v<value_type>;
        constexpr static bool copy_construct_noexcept = is_nothrow_copy_constructible_v<value_type>;
        constexpr static bool move_assign_noexcept = is_nothrow_move_assignable_v<value_type>;
        constexpr static bool move_construct_noexcept = is_nothrow_move_constructible_v<value_type>;

        constexpr static bool copy_construct_container_noexcept = is_nothrow_copy_constructible_v<block_storage_type>;
        constexpr static bool move_construct_container_noexcept = is_nothrow_move_constructible_v<block_storage_type>;

        template <typename... Types>
        constexpr static bool noexcept_construct_from_all = (is_nothrow_constructible_v<value_type, Types> && ...);

        template <typename... Args>
        constexpr static bool construct_noexcept = is_nothrow_constructible_v<value_type, Args...>;

    public:
        [[rythe_always_inline]] constexpr basic_block_array() noexcept(is_nothrow_constructible_v<block_storage_type>);
        [[rythe_always_inline]] constexpr basic_block_array(const basic_block_array& src)
                noexcept(copy_construct_container_noexcept);
        [[rythe_always_inline]] constexpr basic_block_array(basic_block_array&& src)
                noexcept(move_construct_container_noexcept);
        constexpr virtual ~basic_block_array();

        [[rythe_always_inline]] explicit constexpr basic_block_array(allocator_storage allocator) noexcept
            requires(can_allocate);

        [[nodiscard]] [[rythe_always_inline]] constexpr static basic_block_array create_reserved(size_type capacity) noexcept
            requires(can_allocate);

        template <typename... Args>
        [[nodiscard]] [[rythe_always_inline]] constexpr static basic_block_array
                create_in_place(size_type count, Args&&... args) noexcept(construct_noexcept<Args...>);

        [[nodiscard]] [[rythe_always_inline]] constexpr size_type size() const noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr bool is_empty() const noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr size_type capacity() const noexcept;

        [[rythe_always_inline]] constexpr basic_block_array& operator=(const basic_block_array& src)
                noexcept(copy_assign_noexcept && copy_construct_noexcept);
        [[rythe_always_inline]] constexpr basic_block_array& operator=(basic_block_array&& src) noexcept;

        template <typename... Args>
        [[rythe_always_inline]] constexpr void resize(size_type newSize, Args&&... args)
                noexcept(construct_noexcept<Args...> && move_construct_noexcept)
            requires(can_resize);
        [[rythe_always_inline]] constexpr void reserve(size_type newCapacity) noexcept(move_construct_noexcept)
            requires(can_allocate);
        [[rythe_always_inline]] constexpr void reset() noexcept
            requires(can_resize);
        [[rythe_always_inline]] constexpr void shrink_to_fit() noexcept(move_construct_noexcept)
            requires(can_reallocate);

        [[rythe_always_inline]] constexpr void push_back(const value_type& value) noexcept(copy_construct_noexcept)
            requires(can_resize);
        [[rythe_always_inline]] constexpr void push_back(value_type&& value) noexcept(move_construct_noexcept)
            requires(can_resize);

        template <typename... Args>
        [[rythe_always_inline]] constexpr value_type& emplace_back(Args&&... args)
                noexcept(construct_noexcept<Args...> && move_construct_noexcept)
            requires(can_resize);

        [[rythe_always_inline]] constexpr void pop_back() noexcept
            requires(can_resize);

        [[rythe_always_inline]] constexpr void reduce(size_type count = 1ull) noexcept
            requires(can_resize);

        [[rythe_always_inline]] constexpr void clear() noexcept
            requires(can_resize);

        [[nodiscard]] [[rythe_always_inline]] constexpr iterator_type iterator_at(size_type i) noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const_iterator_type iterator_at(size_type i) const noexcept;

        [[nodiscard]] [[rythe_always_inline]] constexpr value_type& at(size_type i) noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const value_type& at(size_type i) const noexcept;

        [[nodiscard]] [[rythe_always_inline]] constexpr value_type& operator[](size_type i) noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const value_type& operator[](size_type i) const noexcept;

        [[nodiscard]] [[rythe_always_inline]] constexpr value_type* data() noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const value_type* data() const noexcept;

        [[nodiscard]] [[rythe_always_inline]] constexpr view_type view() noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const_view_type view() const noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr operator view_type() noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr operator const_view_type() const noexcept;

        // negative count will assume size() - abs(count)
        [[nodiscard]] [[rythe_always_inline]] constexpr view_type subview(size_type offset, diff_type count = diff_npos) noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const_view_type
                subview(size_type offset, diff_type count = diff_npos) const noexcept;

        [[nodiscard]] [[rythe_always_inline]] constexpr value_type& front() noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const value_type& front() const noexcept;

        [[nodiscard]] [[rythe_always_inline]] constexpr value_type& back() noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const value_type& back() const noexcept;

        [[nodiscard]] [[rythe_always_inline]] constexpr iterator_type begin() noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const_iterator_type begin() const noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const_iterator_type cbegin() const noexcept;

        [[nodiscard]] [[rythe_always_inline]] constexpr iterator_type end() noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const_iterator_type end() const noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const_iterator_type cend() const noexcept;

        [[nodiscard]] [[rythe_always_inline]] constexpr reverse_iterator_type rbegin() noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const_reverse_iterator_type rbegin() const noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const_reverse_iterator_type crbegin() const noexcept;

        [[nodiscard]] [[rythe_always_inline]] constexpr reverse_iterator_type rend() noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const_reverse_iterator_type rend() const noexcept;
        [[nodiscard]] [[rythe_always_inline]] constexpr const_reverse_iterator_type crend() const noexcept;

    protected:
        block_storage_type m_blockStorage;
    };

    template <typename T, size_type BlockSize = 512ull, size_type StaticBlockCount = 0ull>
    [[rythe_always_inline]] constexpr bool operator==(
            const basic_block_array<T, BlockSize, StaticBlockCount>& lhs,
            const basic_block_array<T, BlockSize, StaticBlockCount>& rhs) noexcept;

    template <typename T, size_type BlockSize = 512ull, size_type StaticBlockCount = 0ull>
    [[rythe_always_inline]] constexpr bool operator!=(
            const basic_block_array<T, BlockSize, StaticBlockCount>& lhs,
            const basic_block_array<T, BlockSize, StaticBlockCount>& rhs) noexcept
    {
        return !(lhs == rhs);
    }
} // namespace rsl

#include "array.inl"
