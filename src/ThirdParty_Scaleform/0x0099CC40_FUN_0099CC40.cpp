// Candidate for 0x0099CC40 GASObject::GASObject. Check: python tools/daocheck.py <this file>

class GRefCountBaseImpl { public: GRefCountBaseImpl(); virtual ~GRefCountBaseImpl(); int pad[3]; };
class GASObjectInterface { public: GASObjectInterface(); virtual ~GASObjectInterface(); int unk4; };

void __fastcall FUN_00980BA0(char*, void*, void*, unsigned char);

// The GASObject's state record at +0x18: a cleared flag, a 12-byte state set through FUN_00980BA0, two more fields.
struct GASObjectData {
    __forceinline GASObjectData() throw();
    int unk18;
    int unk1C[3];
    int unk28;
    unsigned char unk2C;
};

class GASObject : public GRefCountBaseImpl, public GASObjectInterface {
public:
    GASObject(int* a, int b) throw();
    void vfunction16(int* a, int b);
    void FUN_0099ADF0();
    GASObjectData data;
};

// FUNCTION: 0x0099CC40
GASObject::GASObject(int* a, int b) throw() {
    FUN_0099ADF0();
    ((GASObject*)((char*)this + 0x10))->vfunction16(a, b);
}

__forceinline GASObjectData::GASObjectData() throw() {
    unk18 = 0;
    ((void (__thiscall *)(char*, void*, unsigned char))FUN_00980BA0)((char*)unk1C, 0, 0);
    unk28 = 0;
    unk2C = 0;
}
