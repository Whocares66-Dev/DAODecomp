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

namespace Gff4 { struct Template { virtual void vf() {}  ~Template() {} bool operator==(const Template& o) const { return true; } bool operator<(const Template& o) const { return false; } };  }
// FUNCTION: 0x004DDC20 std::vector<Gff4::Template>::~vector
template class std::vector<Gff4::Template >;
