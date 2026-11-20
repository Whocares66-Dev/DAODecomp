void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    virtual void unk0();
    T* first;
    T* last;
    T* end();
};
}
typedef int A;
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
// FUNCTION: 0x00599D50
template<> int* ECBase::ECDynArray<int>::end() {
    A* f = first;
    if (f != 0) {
        A* l = last;
        if ((unsigned int)(l - f) > 0) {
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

