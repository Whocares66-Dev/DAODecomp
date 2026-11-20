namespace OC3Ent { namespace Face {
class FxName { public: unsigned unk0; ~FxName(); };
void FxFree(void*, unsigned);
} }
void __fastcall FUN_00A140E0(void*);
void FUN_00A1AB80(int, int);
struct FxArray20 {
    char* data; unsigned capacity, size;
    ~FxArray20() {
        FUN_00A1AB80((int)data, (int)(data + size * 20));
        OC3Ent::Face::FxFree(data, capacity * 20);
        data = 0; size = 0; capacity = 0;
    }
};
struct FxArray32 {
    unsigned unk0[3];
    ~FxArray32() { FUN_00A140E0(this); }
};
// The owning 72-byte type has no established name; retain its destructor address.
struct FUN_00A1B4A0_ {
    unsigned unk0;
    OC3Ent::Face::FxName unk4;
    unsigned unk8[10];
    FxArray20 unk30;
    FxArray32 unk3C;
    ~FUN_00A1B4A0_();
};
// Destroys the two member arrays, then releases the name at +4.
// FUNCTION: 0x00A1B4A0
FUN_00A1B4A0_::~FUN_00A1B4A0_() {}

