#include <new>
#include "OC3Ent/Face/FxString.h"
#include "OC3Ent/Face/FxArray.h"

void FUN_00A133A0(OC3Ent::Face::FxString*, OC3Ent::Face::FxString*);

namespace OC3Ent {
namespace Face {

template<>
__forceinline FxArrayBase<FxString>::FxArrayBase(unsigned n) {
    if (n == 0)
        data = 0;
    else
        data = static_cast<FxString*>(FxAlloc(n * sizeof(FxString)));
    size = n;
    length = 0;
}

template<>
__forceinline FxArrayBase<FxString>::~FxArrayBase() {
    FUN_00A133A0(data, data + length);
    FxFree(data, size * sizeof(FxString));
}

template<>
class FxArray<FxString> : public FxArrayBase<FxString> {
public:
    void FUN_00A134E0(unsigned n);
};

template<class T>
__forceinline void FxConstruct(T* dst, const T& src) {
    new (dst) T(src);
}

// Grows the string array, copy-constructing each string before releasing the old storage.
// FUNCTION: 0x00A134E0
void FxArray<FxString>::FUN_00A134E0(unsigned n) {
    if (n > size) {
        FxArrayBase<FxString> temp(n);
        while (temp.length < length) {
            FxConstruct(temp.data + temp.length, data[temp.length]);
            ++temp.length;
        }
        Swap(temp);
    }
}

}
}
