#include <windows.h>
class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned int);
    int pad[3];
};
struct Ref { int pad[2]; LONG count; };
struct UnknownRef { int pad[2]; void (__thiscall **vtable)(UnknownRef*); };
class GFxTextFormat : public GRefCountBaseImpl {
public:
    Ref *unk10, *unk14;
    UnknownRef *unk18;
    int *unk1C;
    unsigned unk20;
    short unk24;
    unsigned short unk26;
    unsigned char unk28;
    unsigned short unk2A;
    GFxTextFormat(const GFxTextFormat&) throw();
};
// Copies a text format and increments its referenced objects.
// FUNCTION: 0x00989810
GFxTextFormat::GFxTextFormat(const GFxTextFormat& other) throw() {
    unk10 = other.unk10;
    InterlockedExchangeAdd(&unk10->count, 1);
    unk14 = other.unk14;
    InterlockedExchangeAdd(&unk14->count, 1);
    UnknownRef* p = other.unk18;
    if (p) p->vtable[0](p);
    unk18 = other.unk18;
    int* q = other.unk1C;
    if (q) ++*q;
    unk1C = other.unk1C;
    unk20 = other.unk20;
    unk24 = other.unk24;
    unk26 = other.unk26;
    unk28 = other.unk28;
    unk2A = other.unk2A;
    SetRefCountMode(1);
}


