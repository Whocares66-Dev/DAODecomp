// Candidate for 0x0058C600 Gff4::ReadUInt16At. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
unsigned short ReadUInt16At(unsigned char* base, int offset);
}

// FUNCTION: 0x0058C600
namespace Gff4 {
unsigned short ReadUInt16At(unsigned char* base, int offset) {
    return *(unsigned short*)(base + offset);
}
}
