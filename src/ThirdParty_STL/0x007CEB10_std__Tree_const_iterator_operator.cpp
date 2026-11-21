#include <map>
#include <string>
namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect {
struct ParameterValue { int d[6]; };
} } } }
typedef std::map<std::wstring, EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::const_iterator CIt;
// FUNCTION: 0x007CEB10 std::_Tree::const_iterator::_Inc
void (CIt::*g_Inc)() = &CIt::_Inc;
