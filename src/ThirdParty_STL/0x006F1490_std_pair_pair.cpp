#include <utility>
namespace std { struct wstring { int pad[7]; wstring(); wstring(const wstring&); ~wstring(); }; }
namespace ECBase {
struct ECString : std::wstring { ECString(); };
template<class T> struct ECDynArray { int pad[7]; ECDynArray(); ECDynArray(const ECDynArray&); };
}
// FUNCTION: 0x006F1490 std::pair<ECBase::ECString,ECBase::ECDynArray<ECBase::ECString>>::pair
template class std::pair<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString>>;
