namespace OC3Ent { namespace Face {
class FxName { public: FxName(const char*); ~FxName(); int unk0; };
class FxString { public: FxString(const char*, unsigned); ~FxString(); int unk0, unk4, unk8; };
class FxLinkFn { public: FxLinkFn(); virtual ~FxLinkFn(); int pad[8]; void FUN_00A12D10(const FxName&); };
struct FxArray { int unk0, unk4, unk8; FxArray() : unk0(0), unk4(0), unk8(0) {} ~FxArray(); };
class FxNegateLinkFn : public FxLinkFn { public: FxNegateLinkFn(); virtual ~FxNegateLinkFn(); FxString unk24; FxArray unk30; };
} }
// Initializes the negate link function and its name.
// FUNCTION: 0x00A11E90
OC3Ent::Face::FxNegateLinkFn::FxNegateLinkFn() : unk24(" y = - x ", -1) { FxName name("negate"); FUN_00A12D10(name); }


