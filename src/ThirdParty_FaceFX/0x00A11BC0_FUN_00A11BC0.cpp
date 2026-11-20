namespace OC3Ent { namespace Face {
class FxName { int x; public: FxName(const char*); ~FxName(); };
class FxString { int x[3]; public: FxString(const char*, unsigned); ~FxString(); };
class FxLinkFn { public: virtual ~FxLinkFn(); FxLinkFn(); char pad[0x20]; void FUN_00A12D10(const FxName&); };
struct Parameter { FxName name; float value; Parameter(const char* s, float v): name(s), value(v) {} };
class FxArray { public: int a,b,c; FxArray():a(0),b(0),c(0) {} ~FxArray(); void FUN_00A109D0(const Parameter&); };
class FxQuadraticLinkFn : public FxLinkFn { public: FxString text; FxArray params; FxQuadraticLinkFn(); virtual ~FxQuadraticLinkFn(); };
// Initializes the quadratic link function and its coefficient.
// FUNCTION: 0x00A11BC0
FxQuadraticLinkFn::FxQuadraticLinkFn() : text(" y = a * x ^2 ", -1) {
 { FxName name("quadratic"); FUN_00A12D10(name); }
 { Parameter p("a", 1.0f); params.FUN_00A109D0(p); }
}
} }

