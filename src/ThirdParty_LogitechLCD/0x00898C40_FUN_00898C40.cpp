#include <windows.h>
#include <stdlib.h>
extern volatile LONG DAT_00c3bbd4;
int FUN_00908F6F();
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T *first, *last, *limit;
    class iterator {
    public:
        vector *owner;
        T *ptr;
        iterator(T *p, vector *v) {
            if (!(v != 0 && v->first <= p && p <= v->last)) _invalid_parameter_noinfo();
            owner = v; ptr = p;
        }
        bool operator==(const iterator &r) const {
            if (!(owner != 0 && owner == r.owner)) _invalid_parameter_noinfo();
            return ptr == r.ptr;
        }
        bool operator!=(const iterator &r) const { return !(*this == r); }
        T &operator*() const {
            if (!owner) _invalid_parameter_noinfo();
            if (!(ptr < owner->last)) _invalid_parameter_noinfo();
            return *ptr;
        }
        iterator &operator++() {
            if (!owner) _invalid_parameter_noinfo();
            if (!(ptr < owner->last)) _invalid_parameter_noinfo();
            ++ptr; return *this;
        }
    };
    iterator begin() { return iterator(first, this); }
    iterator end() { return iterator(last, this); }
};
}
class CLCDBase {
public:
    virtual void FUN_00898C40_slot0();
    virtual void Initialize();
};
class CLCDManager {
public:
    int pad0[0x74/4];
    std::vector<CLCDBase *> unk74;
    int pad84[0x1c/4];
    const wchar_t *unkA0;
    int unkA4, unkA8, unkAC, unkB0, unkB4, unkB8, unkBC, unkC0, unkC4;
    void Initialize();
    int FUN_00898C40(const int *arg, int unused);
};
// Initializes the LCD manager and its associated objects.
// FUNCTION: 0x00898C40
int CLCDManager::FUN_00898C40(const int *arg, int unused)
{
    Initialize();
    for (std::vector<CLCDBase *>::iterator it = unk74.begin(); it != unk74.end(); ++it)
        (*it)->Initialize();
    LONG count = InterlockedIncrement(&DAT_00c3bbd4);
    if (count == 1 && FUN_00908F6F()) {
        InterlockedDecrement(&DAT_00c3bbd4);
        return 0x80004005;
    }
    unkA0 = L"My App";
    unkA4 = 0; unkA8 = 0; unkB4 = -1; unkB8 = 0; unkBC = 0; unkC0 = 0; unkC4 = 0;
    if (arg) {
        unkA0 = (const wchar_t *)arg[0]; unkA4 = arg[1]; unkA8 = arg[2];
        unkAC = arg[3]; unkB0 = arg[4]; unkB4 = arg[5];
    }
    return 0;
}
