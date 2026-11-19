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

namespace Gff4 { struct Template { virtual void vf() {} int d[7];  ~Template() {} bool operator==(const Template& o) const { return d[0] == o.d[0]; } bool operator<(const Template& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x004DDC80 std::vector<Gff4::Template>::operator=
template class std::vector<Gff4::Template >;
