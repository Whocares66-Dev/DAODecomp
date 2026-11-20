#include <map>
#include <string>
#include <vector>
template<> std::basic_string<wchar_t>::~basic_string();
template<> std::vector<std::wstring>::~vector();
namespace EC { namespace Cutscene { namespace Actor {
struct FollowerAniHackEntry {

    std::wstring name;
    std::vector<std::wstring> first;
    std::vector<std::wstring> second;
};
}}}
// FUNCTION: 0x007D9F30 std::_Tree::_Erase
template class std::map<std::wstring, EC::Cutscene::Actor::FollowerAniHackEntry>;


