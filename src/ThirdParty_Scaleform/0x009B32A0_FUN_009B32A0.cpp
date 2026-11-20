class GASObject { public: GASObject(int); };
struct GASNumberObject : GASObject {
    int pad[12];
    double value;
    int pad38[2];
    static void* vftable;
    static void* vftable_at_10;
    GASNumberObject(int);
};
int** __fastcall FUN_0090F280(int** p);
struct Source;
struct FUN_009B2FA0_Class { void FUN_009B2FA0(Source*); };
// FUNCTION: 0x009B32A0
GASNumberObject::GASNumberObject(int arg) : GASObject(0) {
    value = 0.0;
    *(void**)this = &GASNumberObject::vftable;
    *(void**)((char*)this + 0x10) = &GASNumberObject::vftable_at_10;
    FUN_0090F280((int**)((char*)this + 0x38));
    ((FUN_009B2FA0_Class*)this)->FUN_009B2FA0((Source*)arg);
}
