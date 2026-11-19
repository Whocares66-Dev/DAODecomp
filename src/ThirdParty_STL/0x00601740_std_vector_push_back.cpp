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

namespace Gff4 { struct StructReader { int d[4];   bool operator==(const StructReader& o) const { return d[0] == o.d[0]; } bool operator<(const StructReader& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00601740 std::vector<Gff4::StructReader>::push_back
template class std::vector<Gff4::StructReader >;
