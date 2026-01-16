#include <meta>

namespace expr::reflect::c8_access
{
class Secret
{
public:
    int pub;

protected:
    int prot;

private:
    int priv;
};

[[maybe_unused]]
static void run_test()
{
    consteval
    {
        constexpr auto info    = ^^Secret;
        auto           members = std::meta::nonstatic_data_members_of(
            info, std::meta::access_context::unchecked()
        );

        bool found_pub  = false;
        bool found_prot = false;
        bool found_priv = false;

        for(auto m : members)
        {
            if(std::meta::identifier_of(m) == "pub")
            {
                if(!std::meta::is_public(m)) throw "is_public failed";
                if(std::meta::is_private(m)) throw "is_private false positive";
                found_pub = true;
            }
            else if(std::meta::identifier_of(m) == "prot")
            {
                if(!std::meta::is_protected(m)) throw "is_protected failed";
                found_prot = true;
            }
            else if(std::meta::identifier_of(m) == "priv")
            {
                if(!std::meta::is_private(m)) throw "is_private failed";
                if(std::meta::is_public(m)) throw "is_public false positive";
                found_priv = true;
            }
        }

        if(!found_pub || !found_prot || !found_priv)
            throw "Failed to locate all access levels";
    }
}
} // namespace expr::reflect::c8_access
