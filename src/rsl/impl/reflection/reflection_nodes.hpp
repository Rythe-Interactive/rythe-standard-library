#pragma once
#include "../containers/any.hpp"
#include "../containers/string.hpp"

#include "attributes.hpp"

#include "static_data.hpp"

namespace rsl::rfl
{
    class field_node {};
    class function_node {};

    class namespace_node;

    class type_node
    {
    public:


    private:
        //pointer<variant<namespace_node, type_node>> m_parent;
        //dynamic_array<type_node> m_types;
        //dynamic_array<field_node> m_fields;
        //dynamic_array<function_node> m_functions;
    };

    class namespace_node
    {
    public:
        namespace_node& add_namespace(string_view name);

        template <typename T>
        namespace_node& add_type(string_view name);

        template <typename T>
        namespace_node& add_field(string_view name, T* ptr, rsl::array_view<const attribute_data> attributes);

        template <typename T>
        namespace_node& add_function(string_view name, T* ptr, rsl::array_view<const attribute_data> attributes);

        namespace_node& pop_namespace();

    private:
        pointer<namespace_node> m_parent;
        dynamic_array<type_node> m_types;
        dynamic_array<field_node> m_fields;
        dynamic_array<function_node> m_functions;
    };
} // namespace rsl::rfl
