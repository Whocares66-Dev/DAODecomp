#include <map>
#include <string>
namespace EC { namespace Cutscene { namespace Actor { struct FollowerAniHackEntry { int d[15]; }; } } }
typedef std::map<std::wstring, EC::Cutscene::Actor::FollowerAniHackEntry>::const_iterator It;
// FUNCTION: 0x007CD610 std::_Tree::const_iterator::_Inc
void (It::*g_inc)() = &It::_Inc;
