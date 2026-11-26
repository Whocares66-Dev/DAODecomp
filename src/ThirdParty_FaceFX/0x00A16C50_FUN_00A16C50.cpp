#include "OC3Ent/Face/FxArray.h"

namespace OC3Ent {
namespace Face {
void __cdecl FxFree(void* p, unsigned int size);
}
}

struct FxAnimKey20 {
    int unk0[5];
    ~FxAnimKey20();
};

// Destroys each 0x14-byte element in the array and frees the backing buffer.
// FUNCTION: 0x00A16C50
template<>
OC3Ent::Face::FxArray<FxAnimKey20>::~FxArray() {
    FxAnimKey20* end = data + count;
    for (FxAnimKey20* p = data; p != end; ++p) {
        if (p) {
            p->~FxAnimKey20();
        }
    }
    OC3Ent::Face::FxFree(data, capacity * sizeof(FxAnimKey20));
    data = 0;
    count = 0;
    capacity = 0;
}
