#include <vector>
#include <string>
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();
struct OfferTag { std::wstring unk0; int unk1c[2]; };
// FUNCTION: 0x0049CB10 std::vector<OfferTag>::resize
template class std::vector<OfferTag>;
