#include <map>
#include <string>
#include <vector>
namespace std { template<> basic_string<wchar_t>::~basic_string(); }
namespace EC { namespace Cutscene { namespace Actor {
struct FollowerAniHackEntry {
    std::wstring name;
    std::vector<std::wstring> list0;
    std::vector<std::wstring> list1;
    ~FollowerAniHackEntry();
};
} } }
// The extra default key/value follow the 12-byte VC8 tree, as in Map.
struct Map {
    std::map<std::wstring, EC::Cutscene::Actor::FollowerAniHackEntry> map;
    std::wstring defaultKey;
    EC::Cutscene::Actor::FollowerAniHackEntry defaultValue;
    ~Map();
};
// FUNCTION: 0x007E0E90
Map::~Map() {}

