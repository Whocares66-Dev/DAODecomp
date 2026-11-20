#include <string>
#include <utility>
template<> std::wstring::~basic_string();
#pragma inline_depth(0)
class GFxMovieView {
public:
    char pad[8];
    struct VTable { void* unused; void (__fastcall *Release)(GFxMovieView*, int); } *vtable;
};
template<class T> class GPtr {
public:
    T* p;
    __forceinline ~GPtr() { if (p) p->vtable->Release(p, 0); }
};
// FUNCTION: 0x00510A70 std::pair::~pair
void destroy(std::pair<const std::wstring, GPtr<GFxMovieView> >* p) { p->~pair(); }

