#include "TiXmlString.h"

// Initializes the string representation with the requested size and capacity.
// FUNCTION: 0x004B50F0
void __fastcall FUN_004B50F0(TiXmlString* self, void*, unsigned sz, unsigned cap) {
    if (cap) {
        self->rep_ = (char*)new int[(cap + 15) >> 2];
        ((TiXmlString::Rep*)self->rep_)->size = sz;
        self->rep_[sz + sizeof(TiXmlString::Rep)] = 0;
        ((TiXmlString::Rep*)self->rep_)->capacity = cap;
    } else self->rep_ = TiXmlString::nullrep_;
}
