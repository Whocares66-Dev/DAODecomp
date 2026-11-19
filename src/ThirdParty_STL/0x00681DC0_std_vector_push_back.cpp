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

struct unk_8byte { int d[2];   bool operator==(const unk_8byte& o) const { return d[0] == o.d[0]; } bool operator<(const unk_8byte& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00681DC0 std::vector<unk_8byte>::push_back
template class std::vector<unk_8byte >;
