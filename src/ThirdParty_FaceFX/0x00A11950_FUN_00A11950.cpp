namespace OC3Ent { namespace Face {
class FxNamedObject { public: FxNamedObject(); virtual ~FxNamedObject(); int unk4; };
class FxObject { public: FxObject() { unk0=0; unk4=0; unk8=0; unkC=0; } ~FxObject(); int unk0, unk4, unk8, unkC; };
class FxLinkFn : public FxNamedObject { public: FxLinkFn(); FxObject unk8; int unk18, unk1C; unsigned char unk20; };
} }
// Initializes the link function's data to zero.
// FUNCTION: 0x00A11950
OC3Ent::Face::FxLinkFn::FxLinkFn() : unk18(0), unk1C(0), unk20(0) { try {} catch (...) { throw; } }

