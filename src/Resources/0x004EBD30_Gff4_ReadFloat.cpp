// Candidate for 0x004EBD30 Gff4::ReadFloat. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
float ReadFloat(void* base, int fieldOffset);
}

// FUNCTION: 0x004EBD30
namespace Gff4 {
float ReadFloat(void* base, int fieldOffset) {
    return *(float*)((char*)base + fieldOffset);
}
}
