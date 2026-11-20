namespace OC3Ent { namespace Face {
class FxNamedObject {
public:
    FxNamedObject();
    ~FxNamedObject();
    int unk0;
    int unk4;
};

class FxAnimCurve : public FxNamedObject {
public:
    struct FxObjectData { void ClearDword_0x0(); } FxObject_data;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    static int vftable;
    FxAnimCurve();
};
}}

// FUNCTION: 0x00A170D0
OC3Ent::Face::FxAnimCurve::FxAnimCurve() {
    FxObject_data.ClearDword_0x0();
    *(int*)this = (int)&OC3Ent::Face::FxAnimCurve::vftable;
    unkC = 0;
    unk10 = 0;
    unk14 = 0;
    unk18 = -1;
    unk1C = 0;
}
