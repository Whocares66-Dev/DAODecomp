#include <intrin.h>
// Candidate for 0x009DEEE0 FUN_009DEEE0. Check: python tools/daocheck.py <this file>

// A circular list node: next and prev both point back at the node itself.
struct Sentinel9DEEE0 {
    void* next;
    void* prev;
};

// The sentinel at +0x38: its links sit 0x14 bytes in.
struct Tail9DEEE0 {
    int pad[5];
    void* next;
    void* prev;
};

// Stand-in: a list-head style object, reset to empty state.
struct Stub9DEEE0 {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    Sentinel9DEEE0 head2C;
    int unk34;
    Tail9DEEE0 tail38;
    int pad54[3];
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    Stub9DEEE0* FUN_009DEEE0();
};

// FUNCTION: 0x009DEEE0
Stub9DEEE0* Stub9DEEE0::FUN_009DEEE0() {
    Stub9DEEE0* p = this;
    int z = 0;
    p->unk0 = 10;
    p->unk4 = z;
    p->unk8 = z;
    p->unkC = z;
    p->unk10 = z;
    p->unk14 = z;
    p->unk18 = z;
    p->unk1C = z;
    p->unk20 = z;
    p->unk24 = 0x7f;
    p->unk28 = z;
    _ReadWriteBarrier();
    Sentinel9DEEE0* h = &p->head2C;
    h->next = h;
    h->prev = h;
    p->unk34 = z;
    _ReadWriteBarrier();

    Tail9DEEE0* s = &p->tail38;
    s->next = s;
    s->prev = s;
    p->unk60 = z;
    p->unk64 = z;
    p->unk68 = 0x7f;
    p->unk6C = z;
    p->unk70 = z;
    p->unk74 = z;
    p->unk78 = z;
    p->unk7C = z;
    p->unk80 = z;
    return p;
}



