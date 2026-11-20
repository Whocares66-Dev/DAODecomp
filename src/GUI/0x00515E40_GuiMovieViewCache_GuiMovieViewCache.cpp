#include <windows.h>

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

struct TreeHead {
    TreeHead* left;
    TreeHead* parent;
    TreeHead* right;
    char pad[0x2d - 12];
    unsigned char isNil;
};

namespace std {
template<class K, class V> struct _Tree {
    static void* __cdecl _Buyheadnode();
};
}

typedef void (__thiscall *VirtFn)(void*);

struct ViewOps {
    VirtFn addRef;
};
struct ViewObj {
    int a, b;
    ViewOps* ops;
};
typedef void (__fastcall *VirtFn2)(void*, int);

struct TreeMember {
    int cmp;
    TreeHead* head;
    unsigned size;
    TreeMember() {
        head = (TreeHead*)std::_Tree<int, int>::_Buyheadnode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    ~TreeMember();
};

struct ViewPtr {
    void* p;
    ViewPtr() { p = 0; }
    __forceinline void AddRef() {
        ((ViewObj*)p)->ops->addRef(p);
    }
    __forceinline void Release() {
        void** vt = *(void***)((char*)p + 8);
        ((VirtFn2)vt[1])(p, 0);
    }
    __forceinline ~ViewPtr() {
        if (p != 0) Release();
    }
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
    TreeMember tree;         // +0
    std::wstring name;       // +0xc
    ViewPtr view;            // +0x28
};

// FUNCTION: 0x00515E40
GuiMovieViewCache::GuiMovieViewCache(ViewPtr v)
{
    view = v;
}
