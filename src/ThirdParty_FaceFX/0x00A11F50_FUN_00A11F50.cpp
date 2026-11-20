namespace OC3Ent { namespace Face {
class FxName { public: FxName(const char*); ~FxName(); int unk0; };
class FxNamedObject { public: virtual ~FxNamedObject(); int unk4; };
class FxObject { public: int unk0, unk4, unk8, unkC; ~FxObject(); };
class FxLinkFn : public FxNamedObject { public: FxLinkFn(); FxObject unk8; int unk18, unk1C; unsigned char unk20; };
class FxString { public: FxString(const char*, unsigned int); ~FxString(); int unk0, unk4, unk8; };
class FxData { public: FxData() : a(0), b(0), c(0) {} ~FxData(); int a,b,c; };
class FxInverseLinkFn : public FxLinkFn { public: FxInverseLinkFn(); void FUN_00A12D10(const FxName&); FxString unk24; FxData unk30; };
} }
// Initializes the inverse link function and its name.
// FUNCTION: 0x00A11F50
OC3Ent::Face::FxInverseLinkFn::FxInverseLinkFn() : unk24(" y = 1 / x ", -1) { FxName name("inverse"); FUN_00A12D10(name); }

