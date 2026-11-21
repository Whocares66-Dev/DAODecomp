#include <vector>
#include <string>
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();
struct OnlineRec24 { int unk0[2]; std::wstring unk8; };
// FUNCTION: 0x00483D30 std::vector<OnlineRec24>::resize
template class std::vector<OnlineRec24>;
