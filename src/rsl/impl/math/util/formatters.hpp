#pragma once
#include "../../rsl_core.hpp"

#include "../../containers/string.hpp"

#include "../color.hpp"
#include "../matrix/matrix.hpp"
#include "../quaternion/quaternion.hpp"
#include "../vector/vector.hpp"

namespace rsl::log::internal
{
    constexpr const char* parse_float(const fmt::format_parse_context& ctx, char& presentation)
    {
        auto it = ctx.begin();
        const auto end = ctx.end();

        if (!it)
        {
            return nullptr;
        }

        if (it != end && (*it == 'f' || *it == 'e'))
        {
            presentation = *it++;
        }

        rsl_assert_msg_low_impact((it == end || *it == '}'), "invalid format");

        return it;
    }
} // namespace rsl::log::internal

namespace fmt
{
    template <>
    struct formatter<rsl::math::float2> : formatter<float>
    {
        template <typename FormatContext>
        constexpr auto format(const rsl::math::float2& p, FormatContext& ctx)
        {
            auto out = formatter<float>::format(p.x, ctx);
            out = detail::write(out, fmt::string_view(", ", 2ull));
            ctx.advance_to(out);
            return formatter<float>::format(p.y, ctx);
        }
    };

    template <>
    struct formatter<rsl::math::int2> : formatter<int>
    {
        template <typename FormatContext>
        auto format(const rsl::math::int2& p, FormatContext& ctx)
        {
            auto out = formatter<int>::format(p.x, ctx);
            detail::write(out, fmt::string_view(", ", 2ull));
            ctx.advance_to(out);
            return formatter<int>::format(p.y, ctx);
        }
    };

    template <>
    struct formatter<rsl::math::float3> : formatter<float>
    {
        template <typename FormatContext>
        constexpr auto format(const rsl::math::float3& p, FormatContext& ctx)
        {
            auto out = formatter<float>::format(p.x, ctx);
            out = detail::write(out, fmt::string_view(", ", 2ull));
            ctx.advance_to(out);
            out = formatter<float>::format(p.y, ctx);
            out = detail::write(out, fmt::string_view(", ", 2ull));
            ctx.advance_to(out);
            return formatter<float>::format(p.z, ctx);
        }
    };

    template <>
    struct formatter<rsl::math::int3> : formatter<int>
    {
        template <typename FormatContext>
        constexpr auto format(const rsl::math::int3& p, FormatContext& ctx)
        {
            auto out = formatter<int>::format(p.x, ctx);
            out = detail::write(out, fmt::string_view(", ", 2ull));
            ctx.advance_to(out);
            out = formatter<int>::format(p.y, ctx);
            out = detail::write(out, fmt::string_view(", ", 2ull));
            ctx.advance_to(out);
            return formatter<int>::format(p.z, ctx);
        }
    };

    template <>
    struct formatter<rsl::math::float4> : formatter<float>
    {
        template <typename FormatContext>
        constexpr auto format(const rsl::math::float4& p, FormatContext& ctx)
        {
            auto out = formatter<float>::format(p.x, ctx);
            out = detail::write(out, fmt::string_view(", ", 2ull));
            ctx.advance_to(out);
            out = formatter<float>::format(p.y, ctx);
            out = detail::write(out, fmt::string_view(", ", 2ull));
            ctx.advance_to(out);
            out = formatter<float>::format(p.z, ctx);
            out = detail::write(out, fmt::string_view(", ", 2ull));
            ctx.advance_to(out);
            return formatter<float>::format(p.w, ctx);
        }
    };

    // TODO(Glyn): Write a generic matrix formatter.
    template <>
    struct formatter<rsl::math::float3x3>
    {
        char presentation = 'f';

        constexpr const char* parse(format_parse_context& ctx)
        {
            return rsl::log::internal::parse_float(ctx, presentation);
        }

        template <typename FormatContext>
        constexpr auto format(const rsl::math::float3x3& p, FormatContext& ctx) const -> decltype(ctx.out())
        {
            return format_to(
                ctx.out(),
                format_string<float, float, float, float, float, float, float, float, float>(
                    presentation == 'f' ? "({:.1f}, {:.1f}, {:.1f})\n"
                                          "({:.1f}, {:.1f}, {:.1f})\n"
                                          "({:.1f}, {:.1f}, {:.1f})"
                                        : "({:.1e}, {:.1e}, {:.1e})\n"
                                          "({:.1e}, {:.1e}, {:.1e})\n"
                                          "({:.1e}, {:.1e}, {:.1e})"
                ),
                p[0][0], p[0][1], p[0][2], p[1][0], p[1][1], p[1][2], p[2][0], p[2][1], p[2][2]
            );
        }
    };

    template <>
    struct formatter<rsl::math::float4x4>
    {
        char presentation = 'f';

        constexpr const char* parse(format_parse_context& ctx)
        {
            return rsl::log::internal::parse_float(ctx, presentation);
        }

        template <typename FormatContext>
        constexpr auto format(const rsl::math::float4x4& p, FormatContext& ctx) const -> decltype(ctx.out())
        {
            return format_to(
                ctx.out(),
                format_string<float, float, float, float, float, float, float, float, float, float, float, float, float, float, float, float>(
                    presentation == 'f' ? "({:.1f}, {:.1f}, {:.1f}, {:.1f})\n"
                                          "({:.1f}, {:.1f}, {:.1f}, {:.1f})\n"
                                          "({:.1f}, {:.1f}, {:.1f}, {:.1f})\n"
                                          "({:.1f}, {:.1f}, {:.1f}, {:.1f})"
                                        : "({:.1e}, {:.1e}, {:.1e}, {:.1e})\n"
                                          "({:.1e}, {:.1e}, {:.1e}, {:.1e})\n"
                                          "({:.1e}, {:.1e}, {:.1e}, {:.1e})\n"
                                          "({:.1e}, {:.1e}, {:.1e}, {:.1e})"
                ),
                p[0][0], p[0][1], p[0][2], p[0][3], p[1][0], p[1][1], p[1][2], p[1][3], p[2][0], p[2][1], p[2][2],
                p[2][3], p[3][0], p[3][1], p[3][2], p[3][3]
            );
        }
    };

    template <>
    struct formatter<rsl::math::color> : formatter<rsl::math::float4>
    {
        template <typename FormatContext>
        constexpr auto format(const rsl::math::color& p, FormatContext& ctx)
        {
            return formatter<rsl::math::float4>::format(p, ctx);
        }
    };

    template <>
    struct formatter<rsl::math::quat> : formatter<float>
    {
        template <typename FormatContext>
        constexpr auto format(const rsl::math::quat& p, FormatContext& ctx)
        {
            auto out = formatter<float>::format(p.i, ctx);
            out = detail::write(out, fmt::string_view(", ", 2ull));
            ctx.advance_to(out);
            out = formatter<float>::format(p.j, ctx);
            out = detail::write(out, fmt::string_view(", ", 2ull));
            ctx.advance_to(out);
            out = formatter<float>::format(p.k, ctx);
            out = detail::write(out, fmt::string_view(", w: ", 5ull));
            ctx.advance_to(out);
            return formatter<float>::format(p.w, ctx);
        }
    };
} // namespace fmt
