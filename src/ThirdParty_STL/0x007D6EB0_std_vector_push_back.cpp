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

namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect { struct ParameterValue { int d[6];   bool operator==(const ParameterValue& o) const { return d[0] == o.d[0]; } bool operator<(const ParameterValue& o) const { return d[0] < o.d[0]; } };  } } } }
// FUNCTION: 0x007D6EB0 std::vector<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::push_back
template class std::vector<EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue >;
