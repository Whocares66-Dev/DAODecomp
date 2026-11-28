#include <xstring>
namespace std
{
template <> string &string::assign(const string &, size_type, size_type);
template <> string &string::assign(const char *, size_type);
template <> string::basic_string(const string &);
} // namespace std
#include <vector>
#include <map>
#include <string>
#include <algorithm>

namespace Graphics
{
struct MaterialStateEntry
{
    int a, b, c;
    bool flag;
    int e;
    struct Map : std::map<unsigned int, unsigned int>
    {
        int x, y;
        Map &operator=(const Map &o)
        {
            if (this != &o)
            {
                std::map<unsigned int, unsigned int>::operator=(o);
                x = o.x;
                y = o.y;
            }
            return *this;
        }
    };
    Map m;
    std::string s;
    MaterialStateEntry &operator=(const MaterialStateEntry &o);
};

// FUNCTION: 0x004FA350 Graphics::MaterialStateEntry::operator=
MaterialStateEntry &MaterialStateEntry::operator=(const MaterialStateEntry &o)
{
    a = o.a;
    b = o.b;
    c = o.c;
    flag = o.flag;
    e = o.e;
    m = o.m;
    s = o.s;
    return *this;
}
} // namespace Graphics
