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

struct GuiListEntry { virtual void vf() {}  ~GuiListEntry() {} bool operator==(const GuiListEntry& o) const { return true; } bool operator<(const GuiListEntry& o) const { return false; } }; 
// FUNCTION: 0x0060FFE0 std::list<GuiListEntry>::~list
template class std::list<GuiListEntry >;
