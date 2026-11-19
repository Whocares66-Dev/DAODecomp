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

struct NamedEntry { virtual void vf() {}  ~NamedEntry() {} bool operator==(const NamedEntry& o) const { return true; } bool operator<(const NamedEntry& o) const { return false; } }; 
// FUNCTION: 0x006AF770 std::list<NamedEntry>::~list
template class std::list<NamedEntry >;
