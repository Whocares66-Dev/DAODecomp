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

namespace EC { namespace Cutscene { namespace Actor { struct ClipRecord { int d[17]; bool operator==(const ClipRecord& o) const { return d[0] == o.d[0]; } bool operator<(const ClipRecord& o) const { return d[0] < o.d[0]; } }; } } }
namespace std { template<class I, class O> O copy_backward(I first, I last, O result, int extra) { (void)extra; return std::copy_backward(first, last, result); } }
// FUNCTION: 0x007D12F0 std::copy_backward<EC::Cutscene::Actor::ClipRecord*,EC::Cutscene::Actor::ClipRecord*>
template EC::Cutscene::Actor::ClipRecord* std::copy_backward<EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*>(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, int);
