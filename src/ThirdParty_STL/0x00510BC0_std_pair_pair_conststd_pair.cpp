// Candidate for 0x00510BC0 std::pair<const std::wstring, GPtr<GFxMovieDef> >::pair. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <string>
#include <utility>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)



class GFxMovieDef : public GRefCountBaseImpl {
};

// GPtr<T>: smart pointer, one raw pointer; copying bumps the refcount when non-null.
template<class T> class GPtr {
public:
    T* pObject;
    GPtr() : pObject(0) {}
    GPtr& operator=(const GPtr& other) {
        pObject = other.pObject;
        return *this;
    }
    __forceinline GPtr(const GPtr& other) {
        if (other.pObject) other.pObject->AddRef();
        pObject = other.pObject;
    }
};

typedef std::pair<const std::wstring, GPtr<GFxMovieDef> > MoviePair;

#pragma inline_depth(0)

// FUNCTION: 0x00510BC0 std::pair<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > const ,GPtr<GFxMovieDef> >::pair
#include <new>
void CopyMoviePair(MoviePair* dst, const MoviePair& src)
{
    new (dst) MoviePair(src);
}





