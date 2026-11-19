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

struct ScriptVariable { int d[5];   bool operator==(const ScriptVariable& o) const { return d[0] == o.d[0]; } bool operator<(const ScriptVariable& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00703810 std::vector<ScriptVariable>::insert
template class std::vector<ScriptVariable >;
