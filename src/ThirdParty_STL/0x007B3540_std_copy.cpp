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
namespace GUI { namespace HeadPreset { struct Texture { std::vector<int> v; int d[17]; bool operator==(const Texture& o) const { return d[0] == o.d[0]; } bool operator<(const Texture& o) const { return d[0] < o.d[0]; } }; } }
// FUNCTION: 0x007B3540 std::copy<GUI::HeadPreset::Texture*,GUI::HeadPreset::Texture*>
void* g_0_0 = (void*)(GUI::HeadPreset::Texture*(*)(GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*))&std::copy<GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*>;
void* g_0_1 = (void*)(GUI::HeadPreset::Texture*(*)(GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*))&stdext::unchecked_copy<GUI::HeadPreset::Texture*, GUI::HeadPreset::Texture*>;

