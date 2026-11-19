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

namespace Graphics { struct MaterialStateEntry { int d[3];   bool operator==(const MaterialStateEntry& o) const { return d[0] == o.d[0]; } bool operator<(const MaterialStateEntry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x004FA9A0 std::copy<Graphics::MaterialStateEntry*>
void* g_0_0 = (void*)(Graphics::MaterialStateEntry*(*)(Graphics::MaterialStateEntry*,Graphics::MaterialStateEntry*,Graphics::MaterialStateEntry*))&std::copy<Graphics::MaterialStateEntry*,Graphics::MaterialStateEntry* >;
void* g_0_1 = (void*)(Graphics::MaterialStateEntry*(*)(Graphics::MaterialStateEntry*,Graphics::MaterialStateEntry*,Graphics::MaterialStateEntry*))&stdext::unchecked_copy<Graphics::MaterialStateEntry*,Graphics::MaterialStateEntry* >;
