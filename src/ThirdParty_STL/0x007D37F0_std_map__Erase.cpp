#pragma inline_depth(4)
#include <map>
#include <string>
namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect { struct ParameterValue { int d[6]; bool operator==(const ParameterValue& o) const { return d[0] == o.d[0]; } bool operator<(const ParameterValue& o) const { return d[0] < o.d[0]; } }; } } } }
// FUNCTION: 0x007D37F0 std::_Tree::_Erase
template class std::map<std::wstring,EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>;


