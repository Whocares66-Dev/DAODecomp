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
// FUNCTION: 0x007038C0 std::vector<ScriptVariable>::push_back
template class std::vector<ScriptVariable >;
