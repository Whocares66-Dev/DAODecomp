namespace OC3Ent { namespace Face {
class FxName { int x; public: FxName(const char*); ~FxName(); };
class FxString { int x[3]; public: FxString(const char*, unsigned); ~FxString(); };
class FxLinkFn { public: virtual ~FxLinkFn(); FxLinkFn(); char pad[0x20]; void FUN_00A12D10(const FxName&); };
struct Parameter { FxName name; float value; Parameter(const char* s, float v): name(s), value(v) {} };
class FxArray { public: int a,b,c; FxArray():a(0),b(0),c(0) {} ~FxArray(); void FUN_00A108E0(int); void FUN_00A109D0(const Parameter&); };
class FxLinearLinkFn : public FxLinkFn { public: FxString text; FxArray params; FxLinearLinkFn(); virtual ~FxLinearLinkFn(); };
// Initializes the linear link function and its coefficients.
// FUNCTION: 0x00A11A90
FxLinearLinkFn::FxLinearLinkFn() : text(" y = m * x + b ", -1) {
 { FxName name("linear"); FUN_00A12D10(name); }
 params.FUN_00A108E0(2);
 { Parameter p("m", 1.0f); params.FUN_00A109D0(p); }
 { Parameter p("b", 0.0f); params.FUN_00A109D0(p); }
}
} }
