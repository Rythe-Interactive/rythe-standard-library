#pragma once
#include "../containers/string.hpp"
#include "../containers/any.hpp"

#include "attributes.hpp"

namespace rsl::rfl
{
    template <typename T>
    class field_builder;
    template <typename T>
    class function_builder;

    class namespace_builder
    {
    public:
        template<typename T>
        namespace_builder add_type(string_view name);
        namespace_builder add_namespace(string_view name);

        //template <typename T>
        //namespace_builder add_field(string_view name, T* ptr, rsl::array_view<rsl::any<rsl::max_attribute_size>> attributes);

        //template <typename T>
        //namespace_builder add_function(string_view name, T* ptr, rsl::array_view<rsl::any<rsl::max_attribute_size>> attributes);

    };
}
