#include <algorithm>
#include <string>
template<> std::wstring& std::wstring::operator=(const std::wstring&);
namespace EC { namespace Cutscene { namespace Actor {
struct ClipRecord { std::wstring a; std::wstring b; float x; float y; unsigned z; };
}}}
// FUNCTION: 0x007CDA70 std::_Copy_backward_opt<EC::Cutscene::Actor::ClipRecord*,EC::Cutscene::Actor::ClipRecord*>
template EC::Cutscene::Actor::ClipRecord* __cdecl std::_Copy_backward_opt(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
