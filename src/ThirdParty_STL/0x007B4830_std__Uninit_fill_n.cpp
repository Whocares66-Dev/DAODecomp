#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>
class Rec54 { public: Rec54(const Rec54&); std::wstring a,b,c; };
namespace GUI { namespace HeadPreset { struct Texture : ::Rec54 { bool operator==(const Texture& o) const { return &o == this; } bool operator<(const Texture& o) const { return &o == this; } }; } }
// FUNCTION: 0x007B4830 std::_Uninit_fill_n<GUI::HeadPreset::Texture *,unsigned int,GUI::HeadPreset::Texture>
void* force_it = (void*)(void(*)(GUI::HeadPreset::Texture*, unsigned int, const GUI::HeadPreset::Texture&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<GUI::HeadPreset::Texture*, unsigned int, GUI::HeadPreset::Texture>;

