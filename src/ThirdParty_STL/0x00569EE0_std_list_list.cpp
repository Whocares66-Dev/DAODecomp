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

struct Elem4 { virtual void vf() {}  ~Elem4() {} bool operator==(const Elem4& o) const { return true; } bool operator<(const Elem4& o) const { return false; } }; 
// FUNCTION: 0x00569EE0 std::list<Elem4>::~list
template class std::list<Elem4 >;
