namespace Fesl {
struct FeslDate { int unk4, unk8, unkC; FeslDate(); };
}
struct Thing { int pad0[0x148 / 4]; Fesl::FeslDate date; Thing(); };

// FUNCTION: 0x00431350
Thing::Thing() {
    Thing* p = this;
    unsigned char* b = (unsigned char*)p;
    b[0x33c] = 0; b[0x33d] = 0; b[0] = 0; b[0x80] = 0;
    b[0xa0] = 0; b[0x120] = 0; b[0x124] = 0; b[0x128] = 0;
    b[0x150] = 0; b[0x183] = 0; b[0x1b6] = 0; b[0x236] = 0;
    b[0x2b6] = 0; b[0x2f6] = 0;
    *(int*)(b + 0x338) = 1;
}
