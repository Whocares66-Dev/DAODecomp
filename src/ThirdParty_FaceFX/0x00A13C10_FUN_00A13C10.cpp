// Candidate for 0x00A13C10 FUN_00A13C10. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace OC3Ent { namespace Face {
struct FxObject { int unk0, unk4; void vfunction4(void*); };
struct FxNamedObject : FxObject { void vfunction4(void*); };
struct FxTicker { FxTicker* FUN_00A0E350(int); FxTicker* FUN_00A0E3C0(int); };
struct FxName { void FUN_00A0F520(const char*, int, int); };
struct FxUserPropertyData { int unk[4]; void FUN_00A137D0(FxUserPropertyData*); };
class FxFaceGraphNodeUserProperty : public FxNamedObject {
public:
    int unk08;
    int unk0C;
    float unk10;
    FxUserPropertyData unk14;
    void vfunction4(void*);
};
}}

// Registers FxFaceGraphNodeUserProperty metadata and processes its data fields.
// FUNCTION: 0x00A13C10
void OC3Ent::Face::FxFaceGraphNodeUserProperty::vfunction4(void* p) {
    FxNamedObject::vfunction4(p);
    ((FxName*)p)->FUN_00A0F520("FxFaceGraphNodeUserProperty", 0, 0);
    FxTicker* ticker = (FxTicker*)p;
    void* value = p;
    value = (void*)unk08;
    FxTicker* result = ticker->FUN_00A0E350((int)&value)->FUN_00A0E350((int)&unk0C)->FUN_00A0E3C0((int)&unk10);
    unk14.FUN_00A137D0((FxUserPropertyData*)result);
    unk08 = (int)value;
}
