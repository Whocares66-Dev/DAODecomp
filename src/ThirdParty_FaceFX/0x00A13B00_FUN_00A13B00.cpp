namespace OC3Ent { namespace Face {
void FxFree(void*, unsigned);
class FxNamedObject { public: FxNamedObject(); ~FxNamedObject(); virtual void f(); int unk4; };
class FxArray { public: int a,b,c; FxArray():a(0),b(0),c(0) {} ~FxArray() { FxFree(0,0); } void FUN_00A134E0(int); void FUN_00A13630(const FxArray&); };
class FxFaceGraphNodeUserProperty : public FxNamedObject { public: int unk8; int unkC; float unk10; FxArray unk14; FxFaceGraphNodeUserProperty(int); };
// Initializes a property and adds an empty array for type 3.
// FUNCTION: 0x00A13B00
FxFaceGraphNodeUserProperty::FxFaceGraphNodeUserProperty(int type) : unk8(type), unkC(0), unk10(0.0f) { if (unk8 == 3) { unk14.FUN_00A134E0(1); FxArray temp; unk14.FUN_00A13630(temp); } }
} }
