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

namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect {
struct ParameterValue {
    int d[6];
    bool operator==(const ParameterValue& o) const { return d[0] == o.d[0]; }
    bool operator<(const ParameterValue& o) const { return d[0] < o.d[0]; }
};
} } } }

// FUNCTION: 0x007CD4C0 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue,std::less<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > >,std::allocator<std::pair<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > const ,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >,0> >::_Min
template class std::map<std::wstring,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>;
template class std::_Tree<std::_Tmap_traits<std::wstring,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue,std::less<std::wstring>,std::allocator<std::pair<const std::wstring,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >,false> >;
