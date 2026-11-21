#include <vector>
namespace GUI { class AppearanceSliderGroup; }
typedef std::vector<GUI::AppearanceSliderGroup*> SliderVector;
// FUNCTION: 0x00738E10 std::operator==
template bool __cdecl std::operator==<GUI::AppearanceSliderGroup*, std::allocator<GUI::AppearanceSliderGroup*> >(const SliderVector&, const SliderVector&);
