#include "../../include/NameRegistry/Bucket.h"

namespace ECMemory {
void operator_delete(void* p);
}

// From src/Core/0x00A32360_NameRegistry_Bucket_Bucket.cpp
// FUNCTION: 0x00A32360
NameRegistry::Bucket::~Bucket()
{
    NameRegistry::Bucket* self = this;
    std::wstring* p = self->text4;
    if (p != 0) {
        p->~basic_string();
        ECMemory::operator_delete(p);
        self->text4 = 0;
    }
}
