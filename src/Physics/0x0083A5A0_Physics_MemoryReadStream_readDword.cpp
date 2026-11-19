// Candidate for 0x0083A5A0 Physics::MemoryReadStream::readDword. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
struct MemoryReadStream {
    int pad0[2];
    int* unk08;   // read cursor: returns *cursor, then advances it by one dword

    int readDword();
};
}

// FUNCTION: 0x0083A5A0
int Physics::MemoryReadStream::readDword()
{
    int* p = unk08;
    int v = *p;
    unk08 = p + 1;
    return v;
}
