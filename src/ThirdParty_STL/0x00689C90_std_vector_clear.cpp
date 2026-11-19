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

struct unk_20byte { int d[5];   bool operator==(const unk_20byte& o) const { return d[0] == o.d[0]; } bool operator<(const unk_20byte& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00689C90 std::vector<unk_20byte>::clear
template class std::vector<unk_20byte >;
