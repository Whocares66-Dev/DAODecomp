void __cdecl _invalid_parameter_noinfo();

namespace ObjectNodeEmitterBlueprint {
struct Attachment {
    int pad[9];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    void* end();
    T* first;
    T* last;
};
}

typedef ObjectNodeEmitterBlueprint::Attachment A;
struct Iter {
    A* ptr;
    ECBase::ECDynArray<A>* c;
    __forceinline void dec() {
        struct { A* volatile a; A* volatile b; } sv;
        A* old = ptr;
        sv.b = old;
        if (old - 1 > c->last || old - 1 < c->first) _invalid_parameter_noinfo();
        ptr = ptr - 1;
    }
    __forceinline A* get() {
        if (ptr >= c->last) _invalid_parameter_noinfo();
        return ptr;
    }
};

// FUNCTION: 0x00548540
void* ECBase::ECDynArray<ObjectNodeEmitterBlueprint::Attachment>::end()
{
    A* f = first;
    if (f != 0) {
        A* l = last;
        if ((l - f) != 0) {
            if (f > l) _invalid_parameter_noinfo();
            Iter it;
            it.ptr = l;
            it.c = this;
            it.dec();
            it.get();
            return it.ptr + 1;
        }
    }
    return 0;
}
