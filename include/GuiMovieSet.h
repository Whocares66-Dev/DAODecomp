#pragma once
#include <set>

class GuiMovie;

struct LayerLess {
    bool operator()(GuiMovie* a, GuiMovie* b) const;  // 0x00510900
};

struct GuiMovieIter {
    void* cont;
    void* node;
    GuiMovieIter& operator=(const GuiMovieIter& o) {
        cont = o.cont;
        node = o.node;
        return *this;
    }
};

struct SameViewPred {
    void* view;
    SameViewPred(const SameViewPred& o) {
        void* v = o.view;
        if (v != 0) {
            (**(void (__thiscall***)(void*))((char*)v + 8))(v);
        }
        view = v;
    }
    ~SameViewPred() {
        if (view != 0) {
            void** vt = *(void***)((char*)view + 8);
            ((void (__fastcall*)(void*, int))vt[1])(view, 0);
        }
    }
};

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

struct MovieRef : ViewRef { MovieRef(const MovieRef& o) : ViewRef(o) {} };

class GuiMovieSet {
public:
    typedef std::set<GuiMovie*, LayerLess> Set;
    typedef Set::const_iterator iterator;

    void DeleteAll();                                                                                       // 0x00512000
    PairIB Find(ViewRef view);                                                                              // 0x00512100
    PairIB Find(MovieRef movie);                                                                            // 0x00528A30
    static GuiMovieIter* __cdecl FindByView(GuiMovieIter* __restrict out, GuiMovieIter first, GuiMovieIter last, SameViewPred pred);  // 0x00511810
    static void* __cdecl FindByView(void* out, Iter first, Iter last, ViewRef pred);                        // 0x00511810
    void* Advance(void* iterator);                                                                          // 0x00528380
    ~GuiMovieSet();                                                                                         // 0x0052A7B0

    Set movies;  // +0x00: std::set<GuiMovie*, LayerLess> (0x0C bytes)
    void* unkC;  // +0x0C: default value pointer
};
