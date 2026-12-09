#pragma once
#include "../rsl_core.hpp"
#include "../containers/string.hpp"

namespace fmt
{
    template <>
    struct formatter<rsl::id128>
    {
        constexpr auto parse(format_parse_context& ctx) -> format_parse_context::iterator
        {
            rsl_assert_msg_low_impact((ctx.begin() == ctx.end() || *ctx.begin() == '}'), "invalid format");
            return ctx.begin();
        }

        template <typename FormatContext>
        auto format(const rsl::id128& id, FormatContext& ctx) const
        {
            return format_to(
                    ctx.out(),
                    "{:02X}{:02X}{:02X}{:02X}-{:02X}{:02X}-{:02X}{:02X}-{:02X}{:02X}-{:02X}{:02X}{:02X}{:02X}{:02X}{:02X}",
                    id.data8[0],
                    id.data8[1],
                    id.data8[2],
                    id.data8[3],
                    id.data8[4],
                    id.data8[5],
                    id.data8[6],
                    id.data8[7],
                    id.data8[8],
                    id.data8[9],
                    id.data8[10],
                    id.data8[11],
                    id.data8[12],
                    id.data8[13],
                    id.data8[14],
                    id.data8[15]);
        }
    };

    template <>
    struct formatter<rsl::guid_type> : formatter<rsl::id128>
    {
        template <typename FormatContext>
        auto format(const rsl::guid_type& guid, FormatContext& ctx) const
        {
            return formatter<rsl::id128>::format(guid.id, ctx);
        }
    };

    template <>
    struct formatter<rsl::guid_v4> : formatter<rsl::guid_type>
    {
        template <typename FormatContext>
        auto format(const rsl::guid_v4& guid, FormatContext& ctx) const
        {
            return formatter<rsl::guid_type>::format(rsl::guid_type{ .v4 = guid }, ctx);
        }
    };

    template <>
    struct formatter<rsl::guid_v5> : formatter<rsl::guid_type>
    {
        template <typename FormatContext>
        auto format(const rsl::guid_v5& guid, FormatContext& ctx) const
        {
            return formatter<rsl::guid_type>::format(rsl::guid_type{ .v5 = guid }, ctx);
        }
    };

    template <>
    struct formatter<rsl::guid_v6> : formatter<rsl::guid_type>
    {
        template <typename FormatContext>
        auto format(const rsl::guid_v6& guid, FormatContext& ctx) const
        {
            return formatter<rsl::guid_type>::format(rsl::guid_type{ .v6 = guid }, ctx);
        }
    };

    template <>
    struct formatter<rsl::guid_v7> : formatter<rsl::guid_type>
    {
        template <typename FormatContext>
        auto format(const rsl::guid_v7& guid, FormatContext& ctx) const
        {
            return formatter<rsl::guid_type>::format(rsl::guid_type{ .v7 = guid }, ctx);
        }
    };

    template <>
    struct formatter<rsl::guid_v8> : formatter<rsl::guid_type>
    {
        template <typename FormatContext>
        auto format(const rsl::guid_v8& guid, FormatContext& ctx) const
        {
            return formatter<rsl::guid_type>::format(rsl::guid_type{ .v8 = guid }, ctx);
        }
    };
}
