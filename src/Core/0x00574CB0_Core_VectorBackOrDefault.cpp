void __cdecl _invalid_parameter_noinfo();
struct CoreSlot { int a, b; };
extern CoreSlot DAT_00c31c1c;
class Core;
struct CheckedDynIter {
    const Core* _Mycont;
    CoreSlot* _Myptr;
    __forceinline CheckedDynIter(CoreSlot* p, const Core* c);
    __forceinline CheckedDynIter operator-(int off) const;
    __forceinline CoreSlot& operator*() const;
};
class Core {
public:
    int pad0;
    CoreSlot* first;
    CoreSlot* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    template<class T> void* VectorBackOrDefault();
};
__forceinline CheckedDynIter::CheckedDynIter(CoreSlot* p, const Core* c) {
    if (!(c != 0 && c->first <= p && p <= c->last)) _invalid_parameter_noinfo();
    _Mycont = c; _Myptr = p;
}
__forceinline CheckedDynIter CheckedDynIter::operator-(int off) const {
    CheckedDynIter tmp = *this;
    if (!(tmp._Mycont != 0)) _invalid_parameter_noinfo();
    if (!(tmp._Myptr - off <= tmp._Mycont->last && tmp._Myptr - off >= tmp._Mycont->first)) _invalid_parameter_noinfo();
    tmp._Myptr -= off;
    return tmp;
}
__forceinline CoreSlot& CheckedDynIter::operator*() const {
    if (!(_Mycont != 0)) _invalid_parameter_noinfo();
    if (!(_Myptr < _Mycont->last)) _invalid_parameter_noinfo();
    return *_Myptr;
}
// FUNCTION: 0x00574CB0
template<class T> void* Core::VectorBackOrDefault() {
    if (first != 0) {
        CoreSlot* end = last;
        if (size() != 0) {
            CheckedDynIter it(end, this);
            return &*(it - 1);
        }
    }
    return &DAT_00c31c1c;
}
template void* Core::VectorBackOrDefault<unsigned int>();
