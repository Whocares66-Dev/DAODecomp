#include <vector>
#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); }
struct Elem24 {
    int a, b;
    std::wstring text;
    bool operator==(const Elem24& o) const { return a == o.a; }
    bool operator<(const Elem24& o) const { return a < o.a; }
};
// FUNCTION: 0x00561480 std::vector<Elem24>::erase
template class std::vector<Elem24>;
