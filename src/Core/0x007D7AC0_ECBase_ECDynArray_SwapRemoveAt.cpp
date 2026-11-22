// Candidate for 0x007D7AC0 ECBase::ECDynArray<Resources>::SwapRemoveAt.

#include "Resources.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();

// Four-byte resize argument with the original initialization and copy behavior.
struct ResizeValue : Stub {
    ResizeValue() { ClearDword_0x0(); }
    ~ResizeValue() {}
    ResizeValue(const ResizeValue& o) : value(o.value) {}
    int value;
};

namespace std {
template<class T> class vector {
public:
    void resize(unsigned int newSize, ResizeValue value = ResizeValue());
};
}

namespace ECBase {
template<class T> class ECDynArray;

// Checked iterator in the shape of the sibling 0x00814460 / 0x008143F0 (_SECURE_SCL style)
template<class T> struct CheckedDynIter {
    const ECDynArray<T>* _Mycont;
    T* _Myptr;

    __forceinline CheckedDynIter(T* p, const ECDynArray<T>* c) {
        if (!(c != 0 && (T*)c->first <= p && p <= (T*)c->last)) {
            _invalid_parameter_noinfo();
        }
        _Mycont = c;
        _Myptr = p;
    }

    __forceinline CheckedDynIter operator-(int off) const {
        CheckedDynIter tmp = *this;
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

template<class T> class ECDynArray {
public:
    virtual void unk0();
    T* first;
    T* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    void SwapRemoveAt(unsigned int index);
};
}

// FUNCTION: 0x007D7AC0
void ECBase::ECDynArray<Resources>::SwapRemoveAt(unsigned int index)
{
    Resources* pRVar1 = first;
    if (pRVar1 != 0) {
        Resources* pRVar2 = last;
        if (index < size()) {
            CheckedDynIter<Resources> end(pRVar2, this);
            Resources* back = &*(end - 1);
            pRVar1 = first;
            if (pRVar1 > last) {
                _invalid_parameter_noinfo();
            }
            *(Resources* volatile*)&end._Myptr = pRVar1;
            pRVar1 = pRVar1 + index;
            if (pRVar1 > last || pRVar1 < first) {
                _invalid_parameter_noinfo();
            }
            if (pRVar1 >= last) {
                _invalid_parameter_noinfo();
            }
            *pRVar1 = *back;
            int n;
            if (first == 0) {
                n = 0;
            } else {
                n = (int)(last - first);
            }
            ((std::vector<int>*)this)->resize(n - 1);
        }
    }
}


