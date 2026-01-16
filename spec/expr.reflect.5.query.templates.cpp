#include <meta>
#include <vector>

namespace expr::reflect::c5_templates
{
template <typename T, int N>
struct Matrix
{
};

[[maybe_unused]]
static void run_test()
{
    consteval
    {
        using M             = Matrix<float, 4>;
        constexpr auto info = ^^M;

        // 1. Check Specialization properties
        static_assert(!std::meta::has_template_arguments(info));
        static_assert(std::meta::is_type(info));
        static_assert(
            std::meta::has_template_arguments(std::meta::dealias(info))
        );

        // 2. template_of
        // Should return the info for the primary template 'Matrix'
        constexpr auto tmpl = std::meta::template_of(info);
        if(std::meta::identifier_of(tmpl) != "Matrix")
            throw "template_of failed";

        // 3. template_arguments_of
        auto args = std::meta::template_arguments_of(info);
        if(args.size() != 2) throw "Template arg count mismatch";

        // Arg 0: float
        if(args[0] != ^^float) throw "Template arg 0 mismatch";

        // Arg 1: 4 (Value)
        // Note: Depends on if your fork reflects values directly or needs
        // value_of
        if(std::meta::extract<int>(args[1]) != 4)
            throw "Template arg 1 value mismatch";
    }
}
} // namespace expr::reflect::c5_templates
