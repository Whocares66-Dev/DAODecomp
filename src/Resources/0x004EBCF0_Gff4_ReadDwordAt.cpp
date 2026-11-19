// Candidate for 0x004EBCF0 Gff4::ReadDwordAt. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Gff4 {
unsigned int ReadDwordAt(void* base, unsigned int offset);
}

// FUNCTION: 0x004EBCF0
unsigned int Gff4::ReadDwordAt(void* base, unsigned int offset)
{
    return *(unsigned int*)((char*)base + offset);
}
