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
class Rec40 { public: Rec40(const Rec40&); std::wstring name; std::wstring text; int unk38; float unk3c; };
namespace GUI { namespace HeadPreset { struct MaterialValue : Rec40 { ~MaterialValue(); }; } }
// FUNCTION: 0x007B46F0 std::_Uninit_fill_n<GUI::HeadPreset::MaterialValue*>
void* g_0_0 = (void*)(void(*)(GUI::HeadPreset::MaterialValue*,unsigned int,const GUI::HeadPreset::MaterialValue&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<GUI::HeadPreset::MaterialValue*,unsigned int,GUI::HeadPreset::MaterialValue>;


