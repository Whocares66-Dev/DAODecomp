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

namespace InputMapper { struct Entry { int d[10];   bool operator==(const Entry& o) const { return d[0] == o.d[0]; } bool operator<(const Entry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x0087B6D0 std::_Allocate<InputMapper::Entry*>
void* g_0_0 = (void*)(InputMapper::Entry*(*)(unsigned int,InputMapper::Entry*))&std::_Allocate<InputMapper::Entry >;
