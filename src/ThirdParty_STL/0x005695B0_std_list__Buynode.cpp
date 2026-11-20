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

// Element type chosen to match the 0x78-byte VC8 list node.
struct Elem70 { int data[28]; bool operator==(const Elem70&) const { return true; } bool operator<(const Elem70&) const { return true; } };
// FUNCTION: 0x005695B0 std::list<Elem70>::_Buynode
template class std::list<Elem70>;
