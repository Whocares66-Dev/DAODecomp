namespace OC3Ent { namespace Face {
class FxNamedObject { public: int unk0, unk4; FxNamedObject(int); ~FxNamedObject(); };
template<class T> struct FxArray { int unk0, unk4, unk8; void FUN_00A16CB0(const FxArray*); };
class FxAnimCurve : public FxNamedObject {
public:
 struct FxObjectData { int unk0; FxObjectData(const FxObjectData*); } unk8;
 FxArray<int> unkC;
 int unk18, unk1C; static int vftable;
 FxAnimCurve(const FxAnimCurve*);
};
}}
// Copies an animation curve and resets its cached index.
// FUNCTION: 0x00A16ED0
OC3Ent::Face::FxAnimCurve::FxAnimCurve(const FxAnimCurve* other)
 : FxNamedObject((int)other), unk8(other ? &other->unk8 : 0) {
 *(int*)this = (int)&vftable;
 unkC.FUN_00A16CB0(&other->unkC);
 unk18 = -1;
 unk1C = other->unk1C;
}


