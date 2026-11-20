#include <string.h>
struct ScaleformObject {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C();
    virtual void f30(); virtual void f34(); virtual const unsigned char* f38();
    int pad04[6]; unsigned unk1C;
};
struct ScaleformOwner { int pad0[3]; ScaleformObject* unk0C; };
struct ScaleformString { unsigned flags; int pad04[2]; unsigned char text[1]; };
struct ScaleformKey { int pad0[2]; unsigned unk08; ScaleformString* unk0C; int unk10; ScaleformOwner* unk14; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
// Hashes the key text and combines its flags with the owner's flags.
// FUNCTION: 0x0099E000
unsigned __stdcall FUN_0099E000(ScaleformKey* key) {
    const unsigned char* text;
    if ((key->unk0C->flags & 0x7fffffff) == 0)
        text = key->unk14->unk0C->f38();
    else
        text = key->unk0C->text;
    unsigned bits = key->unk08;
    unsigned flags = key->unk14->unk0C->unk1C;
    bits = (bits | flags) & 3;
    return FUN_0090F100(text, strlen((const char*)text), 0x1505) ^ ((flags | bits) & 3);
}

