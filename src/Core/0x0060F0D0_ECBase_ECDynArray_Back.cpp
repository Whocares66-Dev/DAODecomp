#include "ECBase/ECDynArray.h"
void __cdecl _invalid_parameter_noinfo();

namespace ECBase {

// checked iterator in the shape of the VC8 _Vector_const_iterator (_SECURE_SCL), as in 0x008143F0
template<class T>
struct DynArrayIterator {
    const ECDynArray<T>* _Mycont;
    T* _Myptr;

    __forceinline DynArrayIterator(T* p, const ECDynArray<T>* c) {
        if (!(c != 0 && (T*)c->first <= p && p <= (T*)c->last)) {
            _invalid_parameter_noinfo();
        }
        _Mycont = c;
        _Myptr = p;
    }

    __forceinline DynArrayIterator operator-(int off) const {
        DynArrayIterator tmp = *this;
        if (!(tmp._Mycont != 0)) {
            _invalid_parameter_noinfo();
        }
        if (!(tmp._Myptr - off <= (T*)tmp._Mycont->last && tmp._Myptr - off >= (T*)tmp._Mycont->first)) {
            _invalid_parameter_noinfo();
        }
        tmp._Myptr -= off;
        return tmp;
    }

    T& operator*() const {
        if (!(_Mycont != 0)) {
            _invalid_parameter_noinfo();
        }
        if (!(_Myptr < (T*)_Mycont->last)) {
            _invalid_parameter_noinfo();
        }
        return *_Myptr;
    }
};
}

// FUNCTION: 0x0060F0D0 ECBase::ECDynArray<unsigned int>::Back
template unsigned int& ECBase::ECDynArray<unsigned int>::Back();
