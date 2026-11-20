void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    void* unk0;
    T* first;
    T* last;
    T* end;
    class iterator {
    public:
        vector* owner;
        T* ptr;
        __forceinline iterator(T* p, vector* v) : owner(v), ptr(p) {
            if (!v || p < v->first || p > v->last) _invalid_parameter_noinfo();
        }
        __forceinline iterator& operator+=(int n) {
            if (!owner) _invalid_parameter_noinfo();
            if (ptr + n > owner->last || ptr + n < owner->first) _invalid_parameter_noinfo();
            ptr += n;
            return *this;
        }
        __forceinline iterator operator+(int n) const { iterator tmp = *this; return tmp += n; }
        __forceinline T& operator*() const {
            if (!owner) _invalid_parameter_noinfo();
            if (ptr >= owner->last) _invalid_parameter_noinfo();
            return *ptr;
        }
    };
    __forceinline iterator begin() { return iterator(first, this); }
};
}
class CEzLcdPage;
class CEzLcd {
public:
    char pad0[0x2e4];
    CEzLcdPage* page;
    std::vector<CEzLcdPage*> pages;
    int unk2F8;
    int ModifyControlsOnPage(int index);
};
// FUNCTION: 0x00897860
int CEzLcd::ModifyControlsOnPage(int index)
{
    if (index >= unk2F8) return 0;
    page = *(pages.begin() + index);
    return 1;
}
