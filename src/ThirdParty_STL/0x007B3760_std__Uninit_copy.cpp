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
namespace GUI { namespace HeadPreset {
struct Rec4C { std::wstring name; std::wstring texture; int unk38; float unk3C[4]; Rec4C(const Rec4C&); };
struct MaterialVector : Rec4C { MaterialVector(const MaterialVector& o) : Rec4C(o) {} ~MaterialVector(); };
} }
// FUNCTION: 0x007B3760 std::_Uninit_copy<GUI::HeadPreset::MaterialVector *,GUI::HeadPreset::MaterialVector *>
void* g_0_0 = (void*)(GUI::HeadPreset::MaterialVector*(*)(GUI::HeadPreset::MaterialVector*, GUI::HeadPreset::MaterialVector*, GUI::HeadPreset::MaterialVector*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<GUI::HeadPreset::MaterialVector*, GUI::HeadPreset::MaterialVector*>;

