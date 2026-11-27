#include "OC3Ent/Face/FxBone.h"
#include "OC3Ent/Face/FxObject.h"
#include "OC3Ent/Face/FxNamedObject.h"
namespace OC3Ent { namespace Face {




struct UnkElement {
    unsigned unk0;
    FxBone bone;
};

template<class T> struct FxArrayBase {
    T* data;
    unsigned capacity;
    unsigned size;
    ~FxArrayBase();
};

struct UnkBone {
    FxBone bone;
    float unk30[4];
    unsigned unk40;
    float unk44;
    float unk48;
    FxArrayBase<UnkElement> unk4C;
};
}}

using OC3Ent::Face::UnkBone;
// Destroys each master bone list record and its trailing array in the range.
// FUNCTION: 0x00A19440
void FUN_00A19440(UnkBone* first, UnkBone* last) {
    while (first != last) {
        UnkBone* next = first + 1;
        if (first) {
            first->~UnkBone();
            ++first;
        } else {
            first = next;
        }
    }
}
