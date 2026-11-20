#include <intrin.h>
namespace OC3Ent { namespace Face {
class FxNamedObject { public: FxNamedObject(); ~FxNamedObject(); int unk0, unk4; };
class FxAnim : public FxNamedObject { public:
 struct FxObjectData { void ClearDword_0x0(); } unk8;
 int unkC, unk10, unk14; float unk18, unk1C, unk20, unk24; int unk28, unk2C, unk30, unk34, unk38, unk3C, unk40, unk44, unk48, unk4C, unk50;
 static int vftable; FxAnim();
};
}}
// Initializes animation fields to their defaults.
// FUNCTION: 0x00A0D270
OC3Ent::Face::FxAnim::FxAnim() {
 unk8.ClearDword_0x0();
 *(int*)this = (int)&vftable;
 unkC = 0; unk10 = 0; unk14 = 0;
 _ReadWriteBarrier(); unk18 = 0.0f; _ReadWriteBarrier(); unk1C = 1.0f; _ReadWriteBarrier(); unk20 = 0.1599999964237213f; _ReadWriteBarrier(); unk24 = 0.2199999988079071f; _ReadWriteBarrier();
 unk28 = 0; unk2C = 0; unk30 = 0; unk34 = 0; unk38 = 0; unk3C = 0; unk40 = 0; unk44 = 0; unk48 = 0; unk4C = -1; unk50 = 0;
}

