// Candidate for 0x0062F0C0 Gff4::Field::StoreFloat. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
struct Field {
    int pad0[2];
    int unk08;
    void StoreFloat(int offset, float* value);
};
}

// FUNCTION: 0x0062F0C0
void Gff4::Field::StoreFloat(int offset, float* value)
{
    *(float*)(offset + unk08) = *value;
}
