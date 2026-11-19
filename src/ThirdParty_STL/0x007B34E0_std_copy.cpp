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

namespace GUI { namespace HeadPreset { struct MaterialVector { std::wstring w; int d[12];   bool operator==(const MaterialVector& o) const { return d[0] == o.d[0]; } bool operator<(const MaterialVector& o) const { return d[0] < o.d[0]; } };  } }
// FUNCTION: 0x007B34E0 std::copy<GUI::HeadPreset::MaterialVector*>
void* g_0_0 = (void*)(GUI::HeadPreset::MaterialVector*(*)(GUI::HeadPreset::MaterialVector*,GUI::HeadPreset::MaterialVector*,GUI::HeadPreset::MaterialVector*))&std::copy<GUI::HeadPreset::MaterialVector*,GUI::HeadPreset::MaterialVector* >;
void* g_0_1 = (void*)(GUI::HeadPreset::MaterialVector*(*)(GUI::HeadPreset::MaterialVector*,GUI::HeadPreset::MaterialVector*,GUI::HeadPreset::MaterialVector*))&stdext::unchecked_copy<GUI::HeadPreset::MaterialVector*,GUI::HeadPreset::MaterialVector* >;
