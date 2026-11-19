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

namespace Gff4 { struct Template { int d[8];   bool operator==(const Template& o) const { return d[0] == o.d[0]; } bool operator<(const Template& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x004DEC40 std::vector<Gff4::Template>::push_back
template class std::vector<Gff4::Template >;
