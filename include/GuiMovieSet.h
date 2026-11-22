#pragma once

namespace ECBase { class ECString; }
class GFxMovieView;
template<class T> class GPtr;

struct GuiMovie {
    char pad0[0x2c];
    int layer;
    char pad30[0x108 - 0x30];
    GuiMovie(const ECBase::ECString&, GPtr<GFxMovieView>, int sceneId,
             int width, int height, unsigned int flags);
    void SetActive(bool);
    void Rewind();
    void SendMouseMove(int*, bool);
    ~GuiMovie();
};



struct Node { Node* left; Node* parent; Node* right; GuiMovie* value; unsigned char color; unsigned char isnil; };

class GuiMovieSet;
struct GuiMovieIter;
struct SameViewPred;

struct PairIB {
    PairIB();
    void* first;
    void* second;
    bool flag;

};

struct ViewRef {
    void* p;
    ViewRef(const ViewRef& o) {
        void* v = o.p;
        if (v != 0) {
            (**(void (__thiscall***)(void*))((char*)v + 8))(v);
        }
        p = v;
    }
    ~ViewRef() {
        if (p != 0) {
            void** vt = *(void***)((char*)p + 8);
            ((void (__fastcall*)(void*, int))vt[1])(p, 0);
        }
    }
};

struct Iter {
    void* cont;
    void* node;
    Iter(void* c, void* n) : cont(c), node(n) {}
};

struct Tmp12 {
    int a;
    int b;
    int c;
};



namespace std { template<class T> class _Tree_const_iterator; }

struct MovieRef : ViewRef { MovieRef(const MovieRef& o) : ViewRef(o) {} };

class GuiMovieSet {
public:
    static bool __stdcall LayerLess(GuiMovie* a, GuiMovie* b);
    typedef std::_Tree_const_iterator<GuiMovie*> iterator;
    __forceinline iterator begin();
    __forceinline iterator end();
    void DeleteAll();
    PairIB Find(ViewRef view);
    PairIB Find(MovieRef movie);
    static GuiMovieIter* __cdecl FindByView(GuiMovieIter* __restrict out, GuiMovieIter first, GuiMovieIter last, SameViewPred pred);
    static void* __cdecl FindByView(void* out, Iter first, Iter last, ViewRef pred);
    Tmp12 FUN_00513CF0(void* record);
    void Insert(void* record);
    void* Advance(void* iterator);
    void FUN_00529440(void* out, Iter a, Iter b);
    ~GuiMovieSet();
    void* unk0;  // +0x0 own, 2 files; also: int unk0 (own, 1 files), ? unk0 (own, 2 files)
    union { Node* head; void* unk4; };  // +0x4 own, 2 files; also: void* unk4 (own, 2 files), int* head (own, 1 files)
    void* unk8;  // +0x8 own, 3 files; also: int unk8 (own, 2 files)
    void* unkC;  // +0xC own, 3 files
};
