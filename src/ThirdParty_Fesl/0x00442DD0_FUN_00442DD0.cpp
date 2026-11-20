// Candidate for 0x00442DD0 FUN_00442DD0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
class MemoryReadStream {
public:
    void* unk0;
    void* unk4;
    void vfunction8(void* p);
};
}

// Stand-in for the owner of the buffer at +0x14 (its class is not known yet).
class Fesl_Buffer {
public:
    void* unk0;                          // +0x0
    void* unk4;                          // +0x4
    void* unk8;                          // +0x8
    Physics::MemoryReadStream stream;    // +0xc
    unsigned char buf[0x20];             // +0x14
    Fesl_Buffer* Reset();
};

// Resets the buffer pointers to point at the inline buffer.
// FUNCTION: 0x00442DD0
Fesl_Buffer* Fesl_Buffer::Reset() {
    void* zero = 0;
    Physics::MemoryReadStream tmp;
    tmp.vfunction8(zero);
    unsigned char* begin = buf;
    unk0 = zero;
    unk4 = zero;
    unk8 = zero;
    Physics::MemoryReadStream* sub = &stream;
    tmp.unk4 = begin;
    sub->vfunction8(&tmp);
    sub->unk4 = tmp.unk4;
    unk4 = begin;
    unk0 = begin;
    begin += 0x20;
    unk8 = begin;
    return this;
}
