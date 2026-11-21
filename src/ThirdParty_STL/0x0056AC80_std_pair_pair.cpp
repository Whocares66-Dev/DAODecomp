#include <utility>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}
namespace Math {  }
namespace ECBase {
template<class T> struct ECDynArray {
    ECDynArray();
    ECDynArray(const ECDynArray& other);
    ~ECDynArray();
};
}
// FUNCTION: 0x0056AC80 std::pair<std::wstring,ECBase::ECDynArray<Math::VectorUA4f>>::pair
 template class std::pair<std::wstring, ECBase::ECDynArray<Math::VectorUA4f>>;
