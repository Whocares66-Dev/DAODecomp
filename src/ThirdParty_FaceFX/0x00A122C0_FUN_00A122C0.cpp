namespace OC3Ent { namespace Face {
class FxName { int x; public: FxName(const char*); ~FxName(); };
class FxString { int x[3]; public: FxString(const char*, unsigned); ~FxString(); };
class FxLinkFn { public: virtual ~FxLinkFn(); FxLinkFn(); char pad[0x20]; void FUN_00A12D10(const FxName&); };
struct Parameter { FxName name; float value; Parameter(const char* s, float v): name(s), value(v) {} };
class FxArray { public: int a,b,c; FxArray():a(0),b(0),c(0) {} ~FxArray(); void FUN_00A108E0(int); void FUN_00A109D0(const Parameter&); };
class FxClampedLinearLinkFn : public FxLinkFn { public: FxString text; FxArray params; FxClampedLinearLinkFn(); virtual ~FxClampedLinearLinkFn(); };
// Initializes the clamped linear link function and its parameters.
// FUNCTION: 0x00A122C0
FxClampedLinearLinkFn::FxClampedLinearLinkFn() : text(" y = m * x ", -1) {
 { FxName name("clamped linear"); FUN_00A12D10(name); }
 params.FUN_00A108E0(4);
 { Parameter p("m", 1.0f); params.FUN_00A109D0(p); }
 { Parameter p("clampx", 0.0f); params.FUN_00A109D0(p); }
 { Parameter p("clampy", 0.0f); params.FUN_00A109D0(p); }
 { Parameter p("clampdir", 1.0f); params.FUN_00A109D0(p); }
}
} }

