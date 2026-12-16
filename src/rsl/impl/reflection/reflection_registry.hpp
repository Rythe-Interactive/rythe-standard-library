#pragma once
#include "../containers/string.hpp"

#include "reflection_nodes.hpp"

namespace rsl::rfl
{
    class namespace_node;

    class reflection_registry
    {
    public:
        namespace_node& add_namespace(string_view name);

    private:
        dynamic_array<namespace_node> m_namespaces;
    };
}
