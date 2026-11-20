#include <vector>
#include <algorithm>
namespace GUI { class AppearanceSliderGroup; }
typedef GUI::AppearanceSliderGroup* Item;
// FUNCTION: 0x00738DB0 std::_Equal
template bool std::_Equal<Item const*, std::vector<Item>::const_iterator>(Item const*, Item const*, std::vector<Item>::const_iterator, std::random_access_iterator_tag, std::_Range_checked_iterator_tag);
