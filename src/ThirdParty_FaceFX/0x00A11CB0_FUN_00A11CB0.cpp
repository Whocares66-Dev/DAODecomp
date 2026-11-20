namespace OC3Ent { namespace Face {
class FxName { public: FxName(const char*); ~FxName(); int unk0; };
class FxString { public: FxString(const char*, unsigned); ~FxString(); int unk0, unk4, unk8; };
class FxLinkFn { public: FxLinkFn(); virtual ~FxLinkFn(); char pad4[0x20]; void FUN_00A12D10(const FxName&); };
struct FxArrayNames { int unk0, unk4, unk8; FxArrayNames() : unk0(0), unk4(0), unk8(0) {} ~FxArrayNames(); void FUN_00A109D0(const void*); };
class FxCubicLinkFn : public FxLinkFn { public: FxCubicLinkFn(); virtual ~FxCubicLinkFn(); FxString unk24; FxArrayNames unk30; };
// Constructs a cubic link function with its default coefficient.
// FUNCTION: 0x00A11CB0
FxCubicLinkFn::FxCubicLinkFn() : unk24(" y = a * x ^3 ", -1) {
    { FxName name("cubic"); FUN_00A12D10(name); }
    { struct { FxName name; float value; } param = { "a", 1.0f };
    unk30.FUN_00A109D0(&param); }
}
} }

