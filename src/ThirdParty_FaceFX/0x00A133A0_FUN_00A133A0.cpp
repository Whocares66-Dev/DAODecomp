#include "OC3Ent/Face/FxString.h"
// Destroys a range of FaceFX strings (each 12 bytes: the buffer, its capacity and its length).
// FUNCTION: 0x00A133A0
void FUN_00A133A0(OC3Ent::Face::FxString* first, OC3Ent::Face::FxString* last) {
    for (; first != last; first++) {
        if (first != 0) {
            first->~FxString();
        }
    }
}
