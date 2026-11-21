#include <vector>
#include <string>
template<> __declspec(noinline) std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();
struct TintBlock {
    std::wstring text;
    char data[160];
    bool operator==(const TintBlock&) const;
    bool operator<(const TintBlock&) const;
};
// FUNCTION: 0x006B0D60 std::vector<TintBlock>::resize
template class std::vector<TintBlock>;
