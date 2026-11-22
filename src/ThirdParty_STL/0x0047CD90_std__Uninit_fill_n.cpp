#pragma inline_depth(3)
#include <memory>
#include <string>
template __declspec(noinline) std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> __declspec(noinline) std::basic_string<wchar_t>::~basic_string();
struct OnlineRec24 { int a, b; std::wstring text; };

// FUNCTION: 0x0047CD90 std::_Uninit_fill_n<OnlineRec24*,unsigned int,OnlineRec24>
void* force_it = (void*)(void(*)(OnlineRec24*,unsigned int,const OnlineRec24&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<OnlineRec24*,unsigned int,OnlineRec24>;



