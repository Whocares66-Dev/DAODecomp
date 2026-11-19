// Candidate for 0x004D9680 Gff4::Field::LabelLess. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
struct Field {
    static bool LabelLess(void* a, void* b);
};
}

// FUNCTION: 0x004D9680
bool __cdecl Gff4::Field::LabelLess(void* a, void* b)
{
    return *(unsigned int*)a < *(unsigned int*)b;
}
