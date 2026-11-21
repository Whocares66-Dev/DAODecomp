#include <vector>
#include <algorithm>
namespace GUI { namespace HeadPreset {
struct MaterialVector { std::vector<int> value; };
} }
namespace std {
template<> GUI::HeadPreset::MaterialVector* __cdecl _Copy_backward_opt<GUI::HeadPreset::MaterialVector*, GUI::HeadPreset::MaterialVector*>(GUI::HeadPreset::MaterialVector*, GUI::HeadPreset::MaterialVector*, GUI::HeadPreset::MaterialVector*, random_access_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
}
// FUNCTION: 0x007B4530 stdext::_Unchecked_move_backward<GUI::HeadPreset::MaterialVector*,GUI::HeadPreset::MaterialVector*>
GUI::HeadPreset::MaterialVector* (*g_move_backward)(GUI::HeadPreset::MaterialVector*, GUI::HeadPreset::MaterialVector*, GUI::HeadPreset::MaterialVector*) = &stdext::_Unchecked_move_backward<GUI::HeadPreset::MaterialVector*, GUI::HeadPreset::MaterialVector*>;
