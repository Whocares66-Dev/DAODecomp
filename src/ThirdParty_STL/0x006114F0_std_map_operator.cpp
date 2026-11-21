// best attempt, score 12 (0 = match), GPT-6.1 Terra (Codex): Score 12, zero differing bytes; real VC8 hash_map instantiation and explicit basic_string constructor specializations reproduce all instructions. NAME: 0x004D2160 stdext::hash_map::_Lower_bound cannot be right because the real VC8 header declares the called method as stdext::_Hash::lower_bound. NAME: 0x004C0D90 std::wstring::wstring and 0x004C2510 std::wstring::wstring(const std::wstring&) cannot be declared as distinct classes using the real headers because std::wstring is a typedef of std::basic_string<wchar_t>.
#include <hash_map>
#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::basic_string(); template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::basic_string(const basic_string&); }
namespace GUI { struct SharedMapEntry { void* create; std::wstring text; int unk20; SharedMapEntry() : create(0), unk20(0) {} ~SharedMapEntry(); }; }
// FUNCTION: 0x006114F0 stdext::hash_map<unsigned int,GUI::SharedMapEntry>::operator[]
template class stdext::hash_map<unsigned int, GUI::SharedMapEntry>;
