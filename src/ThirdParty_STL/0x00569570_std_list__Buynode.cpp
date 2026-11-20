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

struct Elem64 { int data[16]; bool operator==(const Elem64&) const { return false; } bool operator<(const Elem64&) const { return false; } };
// FUNCTION: 0x00569570 std::list<Elem64>::_Buynode
template class std::list<Elem64>;
