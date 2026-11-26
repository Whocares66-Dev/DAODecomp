#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxBone.h"

namespace OC3Ent {
namespace Face {
void __cdecl FxFree(void* p, unsigned int size);
}
}

struct FxBoneEntry52 {
    unsigned int unk0;
    OC3Ent::Face::FxBone bone;
};

// Destroys each 0x34-byte bone entry in the array and frees the backing buffer.
// FUNCTION: 0x00A187A0
template<>
OC3Ent::Face::FxArray<FxBoneEntry52>::~FxArray() {
    FxBoneEntry52* end = data + count;
    for (FxBoneEntry52* p = data; p != end; ++p) {
        if (p) {
            p->~FxBoneEntry52();
        }
    }
    OC3Ent::Face::FxFree(data, capacity * sizeof(FxBoneEntry52));
    data = 0;
    count = 0;
    capacity = 0;
}
