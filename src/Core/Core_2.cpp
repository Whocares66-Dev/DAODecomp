#include <vector>
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArray.h"

namespace Physics {
struct Contact { int unk[8]; Contact(const Contact&) {} Contact() {} };
}

class Core {
public:
    template<class T> void VectorClear(bool release);
};

void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures { class Morph; }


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

// From src/Core/0x0046DBD0_Core_VectorClear.cpp
// FUNCTION: 0x0046DBD0
template<class T> void Core::VectorClear(bool release)
{
    std::vector<T>& v = *(std::vector<T>*)this;
    if (release) {
        v.erase(v.begin(), v.end());
        std::vector<T> tmp;
        tmp.swap(v);
    } else {
        if (!v.empty()) {
            v.resize(0);
        }
    }
}

template void Core::VectorClear<Physics::Contact>(bool);

// From src/Core/0x00574D10_Core_VectorBackOrDefault.cpp
// FUNCTION: 0x00574D10 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Morph>>::Back
template Multithreading::SynchSafePointer<GraphicsStructures::Morph>& ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::Morph>>::Back();
