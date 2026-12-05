#include "hash.hpp"

#include <meow_hash_x64_aesni.h>

namespace rsl
{
    content_hash hash_content(byte_view bytes) noexcept
    {
        hash_state hashState;
        begin_content_hash(hashState);
        append_content_hash(hashState, bytes);
        return end_content_hash(hashState);

        // Below causes buffer out of bounds read.
        //meow_u128 meow = MeowHash(MeowDefaultSeed, bytes.size(), bytes.data());
    }

    static_assert(alignof(hash_state::internal_state) == alignof(meow_state));
    static_assert(sizeof(hash_state::internal_state) >= sizeof(meow_state));

    static_assert(alignof(decltype(content_hash::value)) == alignof(meow_u128));
    static_assert(sizeof(decltype(content_hash::value)) == sizeof(meow_u128));

    void begin_content_hash(hash_state& hashState) noexcept
    {
        hashState.size = 0ull;
        MeowBegin(reinterpret_cast<meow_state*>(&hashState.internalState), MeowDefaultSeed);
    }

    void append_content_hash(hash_state& hashState, byte_view bytes) noexcept
    {
        hashState.size += bytes.size();
        MeowAbsorb(reinterpret_cast<meow_state*>(&hashState.internalState), bytes.size(), bytes.data());
    }

    content_hash end_content_hash(hash_state& hashState) noexcept
    {
        meow_u128 meow = MeowEnd(reinterpret_cast<meow_state*>(&hashState.internalState), nullptr);
        return content_hash{
            .value = unaligned_load<id128>(&meow),
            .size = hashState.size,
        };
    }
} // namespace rsl
