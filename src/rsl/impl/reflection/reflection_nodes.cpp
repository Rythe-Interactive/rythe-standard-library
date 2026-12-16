#include "reflection_nodes.hpp"

namespace rsl::rfl
{
    namespace_node& rsl::rfl::namespace_node::pop_namespace()
    {
        if (m_parent)
        {
            return *m_parent;
        }
        return *this;
    }
} // namespace rsl::rfl
