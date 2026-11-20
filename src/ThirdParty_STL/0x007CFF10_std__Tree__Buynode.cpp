#include <map>
#include <string>
namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect { struct ParameterValue { int d[6]; bool operator==(const ParameterValue& o) const { return d[0] == o.d[0]; } bool operator<(const ParameterValue& o) const { return d[0] < o.d[0]; } }; } } } }
// FUNCTION: 0x007CFF10 std::_Tree<std::_Tmap_traits<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> >,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue,std::less<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > >,std::allocator<std::pair<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > const ,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue> >,0> >::_Buynode
template class std::map<std::wstring,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>;
