struct FxTicker { FxTicker* FUN_00A0E350(int); };
struct FxArchive { int unk0, unk4; unsigned short FUN_00A0F520(const char*, int, int); };
namespace OC3Ent { namespace Face {
class FxNamedObject { public: int unk0, unk4; void vfunction4(void*); };
template<class T> struct FxArray { int unk0, unk4, unk8; void FUN_00A16D70(FxArchive*); };
class FxAnimCurve : public FxNamedObject { public: int unk8; FxArray<int> unkC; int unk18, unk1C; void FUN_00A17160(FxArchive*); };
}}
// Serializes an animation curve and handles its legacy array data.
// FUNCTION: 0x00A17160
void OC3Ent::Face::FxAnimCurve::FUN_00A17160(FxArchive* archive) {
    FxArchive* saved = archive;
    FxNamedObject::vfunction4(saved);
    unsigned short version = saved->FUN_00A0F520("FxAnimCurve", 0, 0);
    archive = (FxArchive*)unk1C;
    ((FxTicker*)saved)->FUN_00A0E350((int)&archive);
    unk1C = (int)archive;
    if ((saved->unk4 == 0 || saved->unk4 == 1) && version < 1)
        unkC.FUN_00A16D70(saved);
}

