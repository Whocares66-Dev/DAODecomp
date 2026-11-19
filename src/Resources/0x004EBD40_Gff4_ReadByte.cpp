// Candidate for 0x004EBD40 Gff4::ReadByte. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
unsigned char ReadByte(void* base, int fieldOffset);
}

// FUNCTION: 0x004EBD40
unsigned char Gff4::ReadByte(void* base, int fieldOffset)
{
    return *(unsigned char*)((char*)base + fieldOffset);
}
