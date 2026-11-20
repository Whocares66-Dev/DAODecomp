#include <string.h>

struct FUN_004258F0 {
    int unk0[5];
    FUN_004258F0(int);
};

struct FESLBuffer {
    int unk0[5];
    FESLBuffer(int*);
};

// The common polymorphic member type at +0xe4 and +0xf8.
struct Part {
    virtual void f();
    int unk4;
    short unk8;
    short padA;
    Part() : unk4(0), unk8(0) {}
};

struct Array {
    int *unk0, *unk4, *unk8;
    int unkC;
    int *unk10;
    int data[160];
    Array() {
        int* p = data;
        unk10 = p;
        unk4 = p;
        unk0 = p;
        p += 160;
        unk8 = p;
    }
};

struct ListHead {
    int *unk0, *unk4;
    int unk8, unkC;
};

__forceinline int* Prepare(ListHead* head, int* count, int* buffer) {
    memset(head, 0, sizeof(*head));
    *count = 0;
    return buffer;
}

// Address-based stand-in: the executable supplies no class name.
struct Fesl_0042FE80 {
    virtual void FUN_0042FFB0();
    int unk4;
    char unk8[64];
    char unk48;
    char pad49[31];
    int unk68;
    char unk6C[76];
    int unkB8[9];
    int unkDC, unkE0;
    Part unkE4;
    int unkF0, unkF4;
    Part unkF8;
    Array unk104;
    int unk398;
    ListHead unk39C;
    int unk3AC;
    FESLBuffer unk3B0;
    char unk3C4[0x39c];
    int unk760;
    Fesl_0042FE80();
};

// Initializes the embedded buffers, circular list head, and state fields.
// FUNCTION: 0x0042FE80
Fesl_0042FE80::Fesl_0042FE80()
    : unk3B0(Prepare(&unk39C, &unk3AC,
                    (int*)&FUN_004258F0((int)unk3C4))) {
    unk39C.unk0 = (int*)&unk39C;
    unk39C.unk4 = (int*)&unk39C;
    unk39C.unk8 = 0;
    *(char*)&unk39C.unkC = 0;
    unk3AC = 0;
    memset(unk8, 0, 64);
    memset(unk6C, 0, 76);
    memset(unkB8, 0, sizeof(unkB8));
    unk48 = 0;
    unkE0 = 0;
    unkF4 = 0;
    unkDC = 0;
    unkF0 = 0;
    unk4 = 0;
    unk68 = 0;
    unk760 = 0;
}
