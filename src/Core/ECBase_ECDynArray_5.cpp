#include "HttpManager.h"
#include "ECBase/ECDynArray.h"

struct PRCDownloadingContent;
extern "C" void __cdecl _invalid_parameter_noinfo();

// ECDynArray<OnlineRec24>::GetCount: VC8's size() out of line, one COMDAT per element type (as <AddInItem> 0x00479930).
template<class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

void __cdecl _invalid_parameter_noinfo();

namespace Multithreading { class Thread; }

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

}

// From src/Core/0x00479910_ECBase_ECDynArray_GetCount.cpp
// FUNCTION: 0x00479910 ECBase::ECDynArray<OnlineRec24>::GetCount
template unsigned int ECBase::ECDynArray<OnlineRec24>::GetCount();

// From src/Core/0x004A9870_ECBase_ECDynArray_At.cpp
// FUNCTION: 0x004A9870 ECBase::ECDynArray<PRCDownloadingContent*>::At
template void* ECBase::ECDynArray<PRCDownloadingContent*>::At(unsigned int n);

// From src/Core/0x004BC4E0_ECBase_ECDynArray_Back.cpp
// FUNCTION: 0x004BC4E0 ECBase::ECDynArray<Multithreading::Thread*>::Back
template Multithreading::Thread*& ECBase::ECDynArray<Multithreading::Thread*>::Back();
