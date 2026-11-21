#include <map>
#include <string>
namespace EC { namespace Cutscene { namespace Actor { namespace ActionFrameBufferEffect { struct ParameterValue { int data[6]; }; } } } }
typedef std::map<std::wstring, EC::Cutscene::Actor::ActionFrameBufferEffect::ParameterValue>::const_iterator Iter;
// FUNCTION: 0x007CD6A0 std::_Tree::const_iterator::_Dec
void (Iter::*p)() = &Iter::_Dec;
