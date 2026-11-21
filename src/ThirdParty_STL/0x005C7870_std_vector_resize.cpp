#include <vector>
#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); }
namespace SmartData {
struct TokenPath {
    std::wstring text;
    char data[112];
    bool operator==(const TokenPath&) const;
    bool operator<(const TokenPath&) const;
};
}
// FUNCTION: 0x005C7870 std::vector<SmartData::TokenPath>::resize
template class std::vector<SmartData::TokenPath>;

