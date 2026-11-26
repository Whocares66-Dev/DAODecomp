#include <vector>
#include <algorithm>
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECDynArray.h"

class Core {
public:
 template<class T> void VectorRemoveValueUnordered(const T& value);
};

void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures { class ObjectBlueprint; }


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

// From src/Core/0x0046DCB0_Core_VectorRemoveValueUnordered.cpp
// FUNCTION: 0x0046DCB0
template<class T> void Core::VectorRemoveValueUnordered(const T& value) {
 std::vector<T>& v = *(std::vector<T>*)this;
 typename std::vector<T>::iterator it = std::find(v.begin(), v.end(), value);
 if (it != v.end()) {
  *it = v.back();
  v.resize(v.size()-1, 0);
 }
}
template void Core::VectorRemoveValueUnordered<unsigned int>(const unsigned int&);

// From src/Core/0x00574D70_Core_VectorBackOrDefault.cpp
// FUNCTION: 0x00574D70 ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::Back
template Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint>& ECBase::ECDynArray<Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> >::Back();
