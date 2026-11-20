#include <string>
void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
class ECString;
template<class T> class ECDynArray;
template<class T> struct CheckedDynIter {
    const ECDynArray<T>* _Mycont;
    T* _Myptr;
    __forceinline CheckedDynIter(T* p, const ECDynArray<T>* c) {
        if (!(c != 0 && c->first <= p && p <= c->last)) _invalid_parameter_noinfo();
        _Mycont = c; _Myptr = p;
    }
    __forceinline CheckedDynIter operator-(int off) const {
        CheckedDynIter tmp = *this;
        if (!(tmp._Mycont != 0)) _invalid_parameter_noinfo();
        if (!(tmp._Myptr - off <= tmp._Mycont->last && tmp._Myptr - off >= tmp._Mycont->first)) _invalid_parameter_noinfo();
        tmp._Myptr -= off;
        return tmp;
    }
    T& operator*() const {
        if (!(_Mycont != 0)) _invalid_parameter_noinfo();
        if (!(_Myptr < _Mycont->last)) _invalid_parameter_noinfo();
        return *_Myptr;
    }
};
template<class T> class ECDynArray {
public:
    T* back();
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    int pad0; T* first; T* last; static T s_default;
};

}
// FUNCTION: 0x00507730
std::wstring* ECBase::ECDynArray<std::wstring>::back() {
    if (first != 0) {
        std::wstring* end = last;
        if (size() != 0) {
            CheckedDynIter<std::wstring> it(end, this);
            return &*(it - 1);
        }
    }
    return (std::wstring*)&ECDynArray<ECString>::s_default;
}

