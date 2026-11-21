#include "GFxResource.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring { int pad[7]; ~wstring(); };
template<class A, class B> struct pair { A first; B second; ~pair(); };
}


class GFxMovieDef : public GFxResource {};
template<class T> class GPtr {
public:
    ~GPtr() { if (pObject) pObject->Release(); }
    T* pObject;
};

// FUNCTION: 0x00510A10 std::pair<std::wstring const,GPtr<GFxMovieDef>>::~pair
std::pair<const std::wstring, GPtr<GFxMovieDef>>::~pair() {}
