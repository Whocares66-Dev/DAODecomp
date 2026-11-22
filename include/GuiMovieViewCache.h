#pragma once
#include <windows.h>

void operator_delete(void*);
typedef void (__thiscall *VirtFn)(void*);
typedef void (__fastcall *VirtFn2)(void*, int);

struct TreeHead {
    TreeHead* left;
    TreeHead* parent;
    TreeHead* right;
    char pad[0x2d - 12];
    unsigned char isNil;
};
namespace ECBase { class ECString; }
class GFxMovieView;
template<class T> class GPtr;
namespace std {
struct wstring { int pad[7]; wstring(); ~wstring(); };
template<class K, class V> struct _Tree { static void* __cdecl _Buynode(); };
template<class K, class V> struct map {
    int cmp;
    TreeHead* head;
    int size;
    struct iterator { map* owner; void* node; iterator(map* o, void* n) : owner(o), node(n) {} };
    iterator erase(iterator, iterator);
    map() {
        head = (TreeHead*)std::_Tree<int, int>::_Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    __forceinline ~map() {
        erase(iterator(this, head->left), iterator(this, head));
        operator_delete(head);
        head = 0;
        size = 0;
    }
};
}
struct ViewOps { VirtFn addRef; };
struct ViewObj { int a, b; ViewOps* ops; };
struct ViewPtr {
    void* p;
    ViewPtr() { p = 0; }
    __forceinline void AddRef() { ((ViewObj*)p)->ops->addRef(p); }
    __forceinline void Release() {
        void** vt = *(void***)((char*)p + 8);
        ((VirtFn2)vt[1])(p, 0);
    }
    __forceinline ~ViewPtr() { if (p != 0) Release(); }
    __forceinline ViewPtr& operator=(const ViewPtr& o) {
        if (o.p != 0) ((ViewPtr&)o).AddRef();
        if (p != 0) Release();
        p = o.p;
        return *this;
    }
};
class GuiMovieViewCache {
public:
    GuiMovieViewCache(ViewPtr view);
    ~GuiMovieViewCache();
    std::map<ECBase::ECString, GPtr<GFxMovieView> > views;
    std::wstring name;
    ViewPtr view;
};


