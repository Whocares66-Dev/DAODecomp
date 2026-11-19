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

namespace Animation { namespace ModelAnimationTree { struct Entry { std::wstring w; int d[6];  ~Entry(); bool operator==(const Entry& o) const { return d[0] == o.d[0]; } bool operator<(const Entry& o) const { return d[0] < o.d[0]; } }; Entry::~Entry() {} } }
// FUNCTION: 0x008144D0 std::vector<Animation::ModelAnimationTree::Entry>::_Tidy
template class std::vector<Animation::ModelAnimationTree::Entry >;
