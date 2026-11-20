struct GFxGenericCharacter;
struct GFxLogConstants {
    int value;
    GFxLogConstants(const GFxLogConstants& o) { value = o.value; }
};
struct GFxConstShapeCharacterDef { int vf[9]; GFxGenericCharacter* Create(int a, GFxLogConstants log, int unused); };
struct GFxGenericCharacter { int pad; unsigned a; unsigned b; GFxGenericCharacter* GFxGenericCharacter_ctor(GFxConstShapeCharacterDef*, int, GFxLogConstants); };
namespace GMemory { void* __stdcall Alloc(unsigned int); }
// FUNCTION: 0x0095B9C0
GFxGenericCharacter* GFxConstShapeCharacterDef::Create(int a, GFxLogConstants log, int unused) {
    GFxGenericCharacter* p = (GFxGenericCharacter*)GMemory::Alloc(0x70);
    if (p) {
        p->a = 0x56471e89;
        p->b = 0x9fe1234a;
        return p->GFxGenericCharacter_ctor(this, a, log);
    }
    return 0;
}
