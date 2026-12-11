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
    } // namespace internal

    using attribute_accessor = dynamic_any (*)(const void*);

    template <typename T>
    consteval attribute_accessor make_attribute_accessor()
    {
        return &internal::get_as_any<T>;
    }

    struct attribute_data
    {
        id128 type_id;
        const void* data;
        attribute_accessor accessor;
    };

    namespace internal
    {
        template <auto MemberPtr>
        struct bind_field;

        template <typename T, typename ValueType, ValueType T::* MemberPtr>
        struct bind_field<MemberPtr>
        {
            using object_type = T;
            constexpr static auto member_ptr = MemberPtr;
        };

        template <typename FieldBind>
        reference_any access_data_member(reference_any object)
        {
            return make_reference_any(object.cast<typename FieldBind::object_type>()->*FieldBind::member_ptr);
        }

        template <auto MemberPtr>
        struct private_accessor
        {
            static constexpr auto memberPtr = MemberPtr;
            struct accessor;
            struct const_accessor;
        };
    }
    
    using data_member_accessor = reference_any(*)(reference_any);

    template <auto Ptr>
    consteval data_member_accessor make_data_member_accessor()
    {
        if constexpr (is_function_ptr_v<decltype(Ptr)>)
        {
            return Ptr;
        }
        else
        {
            return &internal::access_data_member<internal::bind_field<Ptr>>;
        }
    }

    struct data_member
    {
        string_view name;
        array_view<const attribute_data> attributes;
        access_spec_type access_spec;
        data_member_accessor accessor;
    };

    namespace internal
    {
        template<auto Func>
        struct bind_function;

        template <typename T, typename Ret, typename... ParamTypes, Ret (T::*Func)(ParamTypes...)>
        struct bind_function<Func>
        {
            using object_type = T;
            using param_types = type_sequence<ParamTypes...>;
            constexpr static auto member_ptr = Func;
        };

        template <typename T, typename Ret, typename... ParamTypes, Ret (T::*Func)(ParamTypes...) const>
        struct bind_function<Func>
        {
            using object_type = const T;
            using param_types = type_sequence<ParamTypes...>;
            constexpr static auto member_ptr = Func;
        };

        template <typename FuncBind, size_type... ParamIndices>
        dynamic_any invoke_member_function_impl(reference_any object, array_view<reference_any> params, index_sequence<ParamIndices...>)
        {
            return make_dynamic_any((object.cast<typename FuncBind::object_type>()->*FuncBind::member_ptr)(
                    params[ParamIndices].cast<typename FuncBind::param_types::template type_at<ParamIndices>>()...));
        }

        template <typename FuncBind>
        dynamic_any invoke_member_function(reference_any object, array_view<reference_any> params)
        {
            return invoke_member_function_impl<FuncBind>(object, params, make_index_sequence<FuncBind::param_types::size>{});
        }
    }
    
    using member_function_accessor = dynamic_any(*)(reference_any, array_view<reference_any>);

    template <auto Func>
    consteval member_function_accessor make_member_function_accessor()
    {
        if constexpr (is_function_ptr_v<decltype(Func)>)
        {
            return Func;
        }
        else
        {
            return &internal::invoke_member_function<internal::bind_function<Func>>;
        }
    }

    struct member_function
    {
        string_view name;
        array_view<const attribute_data> attributes;
        access_spec_type access_spec;
        member_function_accessor accessor;
    };
}

namespace rsl
{
    template <typename T>
    struct type_info : public type_info<remove_cvr_t<T>> {};
}
