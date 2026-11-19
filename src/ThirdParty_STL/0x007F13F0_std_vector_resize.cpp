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

namespace Conversation { struct Participant { int d[5];   bool operator==(const Participant& o) const { return d[0] == o.d[0]; } bool operator<(const Participant& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x007F13F0 std::vector<Conversation::Participant>::resize
template class std::vector<Conversation::Participant >;
