namespace rsl
{
    template <typename T, size_type StaticCapacity, bool CanResize, bool CanAllocate, bool CanReallocate, ratio_type GrowthRatio>
    constexpr basic_dynamic_array<T, StaticCapacity, CanResize, CanAllocate, CanReallocate, GrowthRatio>::basic_dynamic_array(
            const container_base& src) noexcept(container_base::copy_construct_container_noexcept)
        : container_base(src)
    {}

    template <typename T, size_type StaticCapacity, bool CanResize, bool CanAllocate, bool CanReallocate, ratio_type GrowthRatio>
    constexpr basic_dynamic_array<T, StaticCapacity, CanResize, CanAllocate, CanReallocate, GrowthRatio>::basic_dynamic_array(
            container_base&& src)
            noexcept(container_base::move_construct_container_noexcept)
        : container_base(rsl::move(src))
    {}

    namespace internal
    {
        template <size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
        [[nodiscard]] [[rythe_always_inline]] constexpr size_type calculate_block_index(const size_type itemIndex) noexcept
        {
            if constexpr (GrowthPolicy == block_array_grow_policy::exponential)
            {
                constexpr static size_type skippedBlocks = log2i(StartBlockSize);
                return log2i((itemIndex >> skippedBlocks) + 1ull);
            }
            else // linear growth
            {
                return itemIndex / StartBlockSize;
            }
        }

        template <size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
        [[nodiscard]] [[rythe_always_inline]] constexpr size_type calculate_block_offset(const size_type blockIndex) noexcept
        {
            if constexpr (GrowthPolicy == block_array_grow_policy::exponential)
            {
                return (StartBlockSize << blockIndex) - StartBlockSize;
            }
            else // linear growth
            {
                return blockIndex * StartBlockSize;
            }
        }
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    constexpr T& block_array_iterator<T, StartBlockSize, GrowthPolicy>::operator*() const noexcept
    {
        //TODO(Glyn): assert here
        const size_type blockIndex = internal::calculate_block_index(m_index);
        return m_blocks[blockIndex][m_index - internal::calculate_block_offset(blockIndex)];
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    constexpr const T* block_array_iterator<T, StartBlockSize, GrowthPolicy>::operator->() const noexcept
    {
        // TODO(Glyn): assert here
        const size_type blockIndex = internal::calculate_block_index(m_index);
        return m_blocks[blockIndex] + (m_index - internal::calculate_block_offset(blockIndex));
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    constexpr block_array_iterator<T, StartBlockSize, GrowthPolicy>& block_array_iterator<T, StartBlockSize, GrowthPolicy>::operator++() noexcept
    {
        ++m_index;
        return *this;
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    constexpr block_array_iterator<T, StartBlockSize, GrowthPolicy> block_array_iterator<T, StartBlockSize, GrowthPolicy>::operator++(int) noexcept
    {
        block_array_iterator tmp = *this;
        ++m_index;
        return tmp;
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    constexpr block_array_iterator<T, StartBlockSize, GrowthPolicy>& block_array_iterator<T, StartBlockSize, GrowthPolicy>::operator--() noexcept
    {
        --m_index;
        return *this;
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    constexpr block_array_iterator<T, StartBlockSize, GrowthPolicy> block_array_iterator<T, StartBlockSize, GrowthPolicy>::operator--(int) noexcept
    {
        block_array_iterator tmp = *this;
        --m_index;
        return tmp;
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    constexpr block_array_iterator<T, StartBlockSize, GrowthPolicy>& block_array_iterator<T, StartBlockSize, GrowthPolicy>::operator+=(const difference_type offset) noexcept
    {
        m_index += offset;
        return *this;
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    constexpr block_array_iterator<T, StartBlockSize, GrowthPolicy>& block_array_iterator<T, StartBlockSize, GrowthPolicy>::operator-=(const difference_type offset) noexcept
    {
        m_index -= offset;
        return *this;
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    constexpr typename block_array_iterator<T, StartBlockSize, GrowthPolicy>::reference_type block_array_iterator<T, StartBlockSize, GrowthPolicy>::operator[](const difference_type idx) const noexcept
    {
        return *(*this + idx);
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    constexpr bool block_array_iterator<T, StartBlockSize, GrowthPolicy>::operator==(const block_array_iterator& rhs) const noexcept
    {
        return m_blocks.data() == rhs.m_blocks.data() && m_index == rhs.m_index;
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    constexpr bool block_array_iterator<T, StartBlockSize, GrowthPolicy>::operator<(const block_array_iterator& rhs) const noexcept
    {
        return m_blocks.data() == rhs.m_blocks.data() && m_index < rhs.m_index;
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    constexpr bool block_array_iterator<T, StartBlockSize, GrowthPolicy>::operator>(const block_array_iterator& rhs) const noexcept
    {
        return m_blocks.data() == rhs.m_blocks.data() && m_index > rhs.m_index;
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    constexpr bool block_array_iterator<T, StartBlockSize, GrowthPolicy>::operator<=(const block_array_iterator& rhs) const noexcept
    {
        return m_blocks.data() == rhs.m_blocks.data() && m_index <= rhs.m_index;
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    constexpr bool block_array_iterator<T, StartBlockSize, GrowthPolicy>::operator>=(const block_array_iterator& rhs) const noexcept
    {
        return m_blocks.data() == rhs.m_blocks.data() && m_index >= rhs.m_index;
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    [[rythe_always_inline]] constexpr block_array_iterator<T, StartBlockSize, GrowthPolicy>
            operator+(const block_array_iterator<T, StartBlockSize, GrowthPolicy>& iter, const diff_type offset) noexcept
    {
        block_array_iterator<T, StartBlockSize, GrowthPolicy> result = iter;
        result.m_index += offset;
        return result;
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    [[rythe_always_inline]] constexpr block_array_iterator<T, StartBlockSize, GrowthPolicy>
            operator+(const diff_type offset, const block_array_iterator<T, StartBlockSize, GrowthPolicy>& iter) noexcept
    {
        block_array_iterator<T, StartBlockSize, GrowthPolicy> result = iter;
        result.m_index += offset;
        return result;
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    [[rythe_always_inline]] constexpr block_array_iterator<T, StartBlockSize, GrowthPolicy>
            operator-(const block_array_iterator<T, StartBlockSize, GrowthPolicy>& iter, const diff_type offset) noexcept
    {
        block_array_iterator<T, StartBlockSize, GrowthPolicy> result = iter;
        result.m_index -= offset;
        return result;
    }

    template <typename T, size_type StartBlockSize, block_array_grow_policy GrowthPolicy>
    [[rythe_always_inline]] constexpr block_array_iterator<T, StartBlockSize, GrowthPolicy>
            operator-(const diff_type offset, const block_array_iterator<T, StartBlockSize, GrowthPolicy>& iter) noexcept
    {
        block_array_iterator<T, StartBlockSize, GrowthPolicy> result = iter;
        result.m_index -= offset;
        return result;
    }

    template <typename T, size_type StartBlockSize, size_type StaticBlockCount, bool FixedBlockCount, block_array_grow_policy GrowthPolicy>
    constexpr basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>::
    basic_block_array() noexcept(is_nothrow_constructible_v<mem_rsc>) {}

    template <typename T, size_type StartBlockSize, size_type StaticBlockCount, bool FixedBlockCount, block_array_grow_policy GrowthPolicy>
    constexpr basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>::basic_block_array(
            const basic_block_array& src) noexcept(container_base::copy_construct_container_noexcept) {}

    template <typename T, size_type StartBlockSize, size_type StaticBlockCount, bool FixedBlockCount, block_array_grow_policy GrowthPolicy>
    constexpr basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>::basic_block_array(
            basic_block_array&& src) noexcept(container_base::move_construct_container_noexcept) {}

    template <typename T, size_type StartBlockSize, size_type StaticBlockCount, bool FixedBlockCount, block_array_grow_policy GrowthPolicy>
    constexpr basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>::~basic_block_array() {}

    template <typename T, size_type StartBlockSize, size_type StaticBlockCount, bool FixedBlockCount, block_array_grow_policy GrowthPolicy>
    constexpr basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>::basic_block_array(
            allocator_storage allocator) noexcept requires (can_allocate) {}

    template <typename T, size_type StartBlockSize, size_type StaticBlockCount, bool FixedBlockCount, block_array_grow_policy GrowthPolicy>
    constexpr basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy> basic_block_array<T, StartBlockSize,
    StaticBlockCount, FixedBlockCount, GrowthPolicy>::create_reserved(size_type capacity) noexcept requires (can_allocate) {}

    template <typename T, size_type StartBlockSize, size_type StaticBlockCount, bool FixedBlockCount, block_array_grow_policy GrowthPolicy>
    template <typename ... Args>
    constexpr basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy> basic_block_array<T, StartBlockSize,
    StaticBlockCount, FixedBlockCount, GrowthPolicy>::create_in_place(
            size_type count,
            Args&&... args) noexcept(construct_noexcept<Args...>) {}

    template <typename T, size_type StartBlockSize, size_type StaticBlockCount, bool FixedBlockCount, block_array_grow_policy GrowthPolicy>
    constexpr basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>& basic_block_array<T, StartBlockSize
    , StaticBlockCount, FixedBlockCount, GrowthPolicy>::operator=(
            const basic_block_array& src) noexcept(copy_assign_noexcept && copy_construct_noexcept) {}

    template <typename T, size_type StartBlockSize, size_type StaticBlockCount, bool FixedBlockCount, block_array_grow_policy GrowthPolicy>
    constexpr basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>& basic_block_array<T, StartBlockSize
    , StaticBlockCount, FixedBlockCount, GrowthPolicy>::operator=(basic_block_array&& src) noexcept {}

    template <typename T, size_type StartBlockSize, size_type StaticBlockCount, bool FixedBlockCount, block_array_grow_policy GrowthPolicy>
    template <typename ... Args>
    constexpr void basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>::resize(
            size_type newSize,
            Args&&... args) noexcept(construct_noexcept<Args...> && move_construct_noexcept) requires (can_resize) {}

    template <typename T, size_type StartBlockSize, size_type StaticBlockCount, bool FixedBlockCount, block_array_grow_policy GrowthPolicy>
    template <typename ... Args>
    constexpr typename basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>::value_type&
        basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>::emplace_back(
                Args&&... args) noexcept(construct_noexcept<Args...> && move_construct_noexcept) requires (can_resize) {}

    template <typename T, size_type StartBlockSize, size_type StaticBlockCount, bool FixedBlockCount, block_array_grow_policy GrowthPolicy>
    constexpr typename basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>::value_type&
        basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>::operator[](size_type i) noexcept {}

    template <typename T, size_type StartBlockSize, size_type StaticBlockCount, bool FixedBlockCount, block_array_grow_policy GrowthPolicy>
    constexpr const typename basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>::value_type&
        basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>::operator[](size_type i) const noexcept {}

    template <typename T, size_type StartBlockSize, size_type StaticBlockCount, bool FixedBlockCount, block_array_grow_policy GrowthPolicy>
    constexpr basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>::operator iterator_view<
            block_array_iterator<T, StartBlockSize, GrowthPolicy>>() noexcept
    {}

    template <typename T, size_type StartBlockSize, size_type StaticBlockCount, bool FixedBlockCount, block_array_grow_policy GrowthPolicy>
    constexpr basic_block_array<T, StartBlockSize, StaticBlockCount, FixedBlockCount, GrowthPolicy>::operator iterator_view<
            const_iterator<block_array_iterator<T, StartBlockSize, GrowthPolicy>>>() const noexcept
    {}

    template <typename T, size_type BlockSize, size_type StaticBlockCount>
    constexpr bool operator==(
            const basic_block_array<T, BlockSize, StaticBlockCount>& lhs,
            const basic_block_array<T, BlockSize, StaticBlockCount>& rhs) noexcept {}
} // namespace rsl
