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

void __cdecl _invalid_parameter_noinfo();

static __forceinline void CheckSame(void* c, void* self)
{
    if (c == 0 || c != self)
        _invalid_parameter_noinfo();
}

namespace std {
    void* __cdecl find(void* out, Iter first, Iter last, ViewRef val);
}

class GuiMovieSet {
public:
    PairIB Find(ViewRef movie);
    void* unk0;
    void* unk4;
    void* unk8;
    void* unkC;
};

// FUNCTION: 0x00528A30
PairIB GuiMovieSet::Find(ViewRef movie)
{
    void* buf[2];
    PairIB r;
    Iter* pr = (Iter*)std::find(buf, Iter(this, *(void**)unk4), Iter(this, unk4), movie);
    r.first = pr->cont;
    r.second = pr->node;
    Iter e(this, unk4);
    CheckSame(r.first, this);
    if (r.second != e.node)
        r.flag = true;
    return r;
}
