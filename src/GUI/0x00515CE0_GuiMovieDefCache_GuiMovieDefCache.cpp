#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring { int pad[7]; wstring(); ~wstring(); };

template<class T> struct _Tree {
    int unk0; void* head; unsigned size;
    static void* _Buynode();
    __forceinline _Tree() {
        head = _Buynode();
        ((unsigned char*)head)[0x2d] = 1;
        ((int*)head)[1] = (int)head;
        ((int*)head)[0] = (int)head;
        ((int*)head)[2] = (int)head;
        size = 0;
    }
    ~_Tree();
};
}
template<class T> class SmartPtr {
public:
    T* p;
    SmartPtr() : p(0) {}
    SmartPtr(T* x) : p(x) { if (p) reinterpret_cast<GRefCountBaseImpl*>(p)->AddRef(); }
    ~SmartPtr() { if (p) p->Release(); }
    SmartPtr& operator=(const SmartPtr& o) { if (o.p) reinterpret_cast<GRefCountBaseImpl*>(o.p)->AddRef(); if (p) p->Release(); p = o.p; return *this; }
};
class GuiMovieDefCache {
public:
    std::_Tree<int> tree;
    std::wstring name;
    SmartPtr<GFxResource> movie;
    GuiMovieDefCache(SmartPtr<GFxResource> def);
};
// FUNCTION: 0x00515CE0
GuiMovieDefCache::GuiMovieDefCache(SmartPtr<GFxResource> def) : tree(), name(), movie() {
    movie = def;
}



