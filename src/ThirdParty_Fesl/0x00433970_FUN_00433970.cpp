// Constructor of a Fesl class (name not known yet): stores its vftable, the owner pointer,
// two stream sub-objects with their buffers, two FeslDateTime members, then points the owner back at the first stream.

namespace Physics {
class MemoryReadStream {
public:
    void* unk0;
    void* unk4;
    void vfunction8(void* p);
};
}

// Stand-in from the matched Fesl_Buffer::Reset (0x00442DD0).
class Fesl_Buffer {
public:
    void* unk0;                          // +0x0
    void* unk4;                          // +0x4
    void* unk8;                          // +0x8
    Physics::MemoryReadStream stream;    // +0xc
    unsigned char buf[0x20];             // +0x14
    Fesl_Buffer* Reset();
};

namespace Fesl {
class FeslDateData {
public:
    FeslDateData() { unk4 = 1; unk5 = 1; unk8 = 0; unk6 = 0x7b2; }
    unsigned char unk4, unk5;
    unsigned short unk6;
    unsigned char unk8, unk9, unkA;
};
class FeslDateTime : public FeslDateData {
public:
    FeslDateTime();
};
}

// Stand-in for the object that receives a pointer to the first stream at +0x70.
class FeslOwner {
public:
    char pad0[0x70];
    class FeslStream* stream70;
};

// A stream: vftable, a buffer at +4 (reset on construction), two zeroed ints at +0x38/+0x3c.
class FeslStream {
public:
    virtual void vfunction0();
    Fesl_Buffer buffer;                  // +0x4
    int unk38;                           // +0x38
    int unk3C;                           // +0x3c
    FeslStream() { buffer.Reset(); unk38 = 0; unk3C = 0; }
};

class FeslHolder {
public:
    FeslHolder(FeslOwner* owner);
    virtual void vfunction0();
    FeslOwner* owner;                    // +0x4
    FeslStream stream1;                  // +0x8
    FeslStream stream2;                  // +0x48
    Fesl::FeslDateTime date1;            // +0x88
    char pad94[4];                       // +0x90
    Fesl::FeslDateTime date2;            // +0x94
};

// FUNCTION: 0x00433970
FeslHolder::FeslHolder(FeslOwner* p) : owner(p) {
    if (owner != 0) {
        owner->stream70 = &stream1;
    }
}
