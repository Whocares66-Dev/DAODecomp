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

namespace ECFileAccess { struct DirectoryEntry { std::wstring w; int d[5];   bool operator==(const DirectoryEntry& o) const { return d[0] == o.d[0]; } bool operator<(const DirectoryEntry& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x004C8EC0 std::list<ECFileAccess::DirectoryEntry>::_Buynode
template class std::list<ECFileAccess::DirectoryEntry >;
