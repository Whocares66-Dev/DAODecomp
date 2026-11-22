// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x007B5030 std::uninitialized_fill_n<GUI::HeadPreset::MaterialValue*,unsigned int,GUI::HeadPreset::MaterialValue> cannot be right because the VC8 vector::_Insert_n calls vector::_Ufill, and the existing matched source 0x007B5030_std_uninitialized_fill_n.cpp instantiates vector::_Ufill. Zero bytes differ; only this reference name fails.
#include <vector>
#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); }
class Rec40 { public: std::wstring name, text; int unk38; float unk3C; Rec40(); Rec40(const Rec40&); };
namespace GUI { namespace HeadPreset { struct MaterialValue { Rec40 value; }; } }
// FUNCTION: 0x007B5640 std::vector<GUI::HeadPreset::MaterialValue>::_Insert_n
template class std::vector<GUI::HeadPreset::MaterialValue>;
