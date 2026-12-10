#pragma once
#include "../containers/any.hpp"
#include "../containers/views.hpp"

namespace rsl::rfl
{
    template<typename T>
    class field_builder;
    template <typename T>
    class function_builder;

    enum struct access_spec_type
    {
        public_access,
        private_access,
        protected_access,
    };

    class type_builder
    {
    public:
        template<typename T>
        type_builder add_attribute(T value = {});

        template<typename T>
        type_builder add_field(string_view name, field_builder<T> field, access_spec_type accessSpec = access_spec_type::public_access);

        template <typename T>
        type_builder add_function(string_view name, function_builder<T> function, access_spec_type accessSpec = access_spec_type::public_access);
    };

    namespace internal
    {
        template <typename T>
        dynamic_any get_as_any(const void* data)
        {
            return make_dynamic_any(*static_cast<const T*>(data));
        }

        template<typename...>
        struct bind_function;

        template<typename T, typename Ret, typename... ParamTypes>
        struct bind_function<Ret(T::*)(ParamTypes...)>
        {
            using object_type = T;
            using function_type = Ret(T::*)(ParamTypes...);
            constexpr static bool is_const = false;
        };

        template<typename T, typename Ret, typename... ParamTypes>
        struct bind_function<Ret(T::*)(ParamTypes...) const>
        {
            using object_type = const T;
            using function_type = Ret (T::*)(ParamTypes...) const;
            using param_types = type_sequence<ParamTypes...>;
            constexpr static bool is_const = true;
        };

        template <typename FuncBind, FuncBind::function_type Func, size_type... ParamIndices>
        dynamic_any invoke_member_function(reference_any object, array_view<reference_any> params)
        {
            return make_dynamic_any((object.cast<typename FuncBind::object_type>()->*Func)(params[ParamIndices], ...));
        }

        template <typename FuncBind, FuncBind::type Func>
        dynamic_any invoke_const_member_function(reference_any object)
        {
            return make_dynamic_any((object.cast<typename FuncBind::object_type>()->*Func)());
        }
    }

    using get_as_any_func = rsl::dynamic_any(*)(const void*);

    struct attribute_data
    {
        id128 type_id;
        const void* data;
        get_as_any_func get_as_any;
    };

    struct data_member {
        string_view name;
        array_view<const attribute_data> attributes;
        access_spec_type access_spec;
    };
}

namespace rsl
{
    template <typename T>
    struct type_info : public type_info<remove_cvr_t<T>> {};
}
