#include <memory>
#include <string>
class Rec40 { public: std::wstring name; std::wstring text; int unk38; float unk3C; Rec40(const Rec40&); ~Rec40(); };
namespace GUI { namespace HeadPreset { struct MaterialValue { Rec40 value; ~MaterialValue(); }; }}
// FUNCTION: 0x007B36C0 std::_Uninit_copy<GUI::HeadPreset::MaterialValue *,GUI::HeadPreset::MaterialValue *>
template GUI::HeadPreset::MaterialValue* std::_Uninit_copy(GUI::HeadPreset::MaterialValue*, GUI::HeadPreset::MaterialValue*, GUI::HeadPreset::MaterialValue*, std::allocator<GUI::HeadPreset::MaterialValue>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
