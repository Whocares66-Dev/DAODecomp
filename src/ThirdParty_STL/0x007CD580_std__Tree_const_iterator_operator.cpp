#include <map>
#include <string>
namespace EC { namespace Cutscene { namespace Actor { struct FollowerAniHackEntry { int unk[15]; }; } } }
typedef std::map<std::wstring, EC::Cutscene::Actor::FollowerAniHackEntry>::const_iterator Iter;
// FUNCTION: 0x007CD580 std::_Tree::const_iterator::_Dec
void (Iter::*p)() = &Iter::_Dec;
