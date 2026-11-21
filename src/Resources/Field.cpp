#include "../../include/Gff4/Field.h"

namespace Endian {
void SwapUInt32(void* p);
}

// From src/Resources/0x004D9680_Gff4_Field_LabelLess.cpp
// FUNCTION: 0x004D9680
bool __cdecl Gff4::Field::LabelLess(void* a, void* b)
{
    return *(unsigned int*)a < *(unsigned int*)b;
}

// From src/Resources/0x0062F0C0_Gff4_Field_StoreFloat.cpp
// FUNCTION: 0x0062F0C0
void Gff4::Field::StoreFloat(int offset, float* value)
{
    *(float*)(offset + unk08) = *value;
}

// From src/Resources/0x00A2A5B0_Gff4_Field_SwapEndian.cpp
// FUNCTION: 0x00A2A5B0
void Gff4::Field::SwapEndian()
{
    void* p = this;
    int n = 3;
    do {
        Endian::SwapUInt32(p);
        p = (char*)p + 4;
        n = n - 1;
    } while (n != 0);
}
