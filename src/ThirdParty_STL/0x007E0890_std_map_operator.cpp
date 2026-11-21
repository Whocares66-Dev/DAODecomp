#include <map>
#include <string>
namespace EC { namespace Cutscene { namespace Actor {
struct FollowerAniHackEntry {
    FollowerAniHackEntry();
    FollowerAniHackEntry(const FollowerAniHackEntry&);
    ~FollowerAniHackEntry();
    int data[15];
};
}}}
// FUNCTION: 0x007E0890 std::map<std::basic_string<wchar_t>,EC::Cutscene::Actor::FollowerAniHackEntry>::operator[]
template class std::map<std::wstring, EC::Cutscene::Actor::FollowerAniHackEntry>;
