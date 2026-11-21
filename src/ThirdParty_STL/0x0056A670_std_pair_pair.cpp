#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
template<class A, class B> struct pair {
    A first;
    B second;
    pair(const pair& source) : first(source.first), second(source.second) {}
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(const ECDynArray& other);
    ~ECDynArray();
};
}

namespace Math {

}

// FUNCTION: 0x0056A670 std::pair<std::wstring,ECBase::ECDynArray<Math::VectorUA4f> >::pair<std::wstring,ECBase::ECDynArray<Math::VectorUA4f> >
template class std::pair<std::wstring, ECBase::ECDynArray<Math::VectorUA4f> >;
