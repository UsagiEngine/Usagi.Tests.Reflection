#include <meta>

namespace expr::reflect::c12_lambdas
{
[[maybe_unused]]
static void run_test()
{
    // Shio: Lambda test logic moved to consteval block for static verification
    consteval
    {
        int  capture_val = 10;
        auto l = [capture_val](int param) { return param + capture_val; };

        constexpr auto info = ^^decltype(l);

        // 1. Check it's a class type
        static_assert(std::meta::is_class_type(info));
        // P2996: is_lambda usually doesn't exist, but it behaves like a class.

        // 2. Find the Call Operator and 3. Check Captures
        auto members =
            std::meta::members_of(info, std::meta::access_context::unchecked());
        bool found_call_op       = false;
        bool found_capture_field = false;

        for(auto m : members)
        {
            if(std::meta::is_function(m) &&
                std::meta::identifier_of(m) == "operator()")
            {
                found_call_op = true;

                // Check params
                auto params = std::meta::parameters_of(m);
                if(params.size() != 1) throw "Lambda param count wrong";
                if(std::meta::type_of(params[0]) != ^^int)
                    throw "Lambda param type wrong";
            }

            // Shio: is_static -> is_static_member
            if(std::meta::is_variable(m) && !std::meta::is_static_member(m))
            {
                // This is likely the capture
                if(std::meta::type_of(m) == ^^int)
                {
                    found_capture_field = true;
                }
            }
        }

        if(!found_call_op) throw "Could not find lambda operator()";
        if(!found_capture_field)
            throw "Could not find captured variable in lambda layout";
    }
}
} // namespace expr::reflect::c12_lambdas
