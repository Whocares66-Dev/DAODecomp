#include <vector>
#include <string>
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();
struct OnlineRec24 { int unk0, unk4; std::wstring text; };
// FUNCTION: 0x004818D0 std::vector<OnlineRec24>::erase
template class std::vector<OnlineRec24>;
