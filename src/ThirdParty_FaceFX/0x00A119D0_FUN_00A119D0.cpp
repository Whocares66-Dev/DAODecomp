namespace OC3Ent { namespace Face {
class FxName { public: FxName(const char*); ~FxName(); int unk0; };
class FxString { public: FxString(const char*, unsigned); ~FxString(); int unk0, unk4, unk8; };
class FxNamedObject { public: FxNamedObject(); virtual ~FxNamedObject(); int unk4; };
class FxObject { public: ~FxObject(); int unk0, unk4, unk8, unkC; };
class FxLinkFn : public FxNamedObject { public: FxLinkFn(); FxObject unk8; int unk18, unk1C; unsigned char unk20; };
struct FxArrayNames { int unk0, unk4, unk8; FxArrayNames() : unk0(0), unk4(0), unk8(0) {} ~FxArrayNames(); };
class FxNullLinkFn : public FxLinkFn { public: FxNullLinkFn(const char*); virtual ~FxNullLinkFn(); void FUN_00A12D10(const FxName&); FxString unk24; FxArrayNames unk30; };
} }
// Constructs a deprecated null link function and assigns its name.
// FUNCTION: 0x00A119D0
OC3Ent::Face::FxNullLinkFn::FxNullLinkFn(const char* name) : unk24(" This link function type has been deprecated. ", -1) { FUN_00A12D10(name); }



