namespace OC3Ent { namespace Face {
class FxName { public: FxName(const char*); ~FxName(); int unk0; };
class FxString { public: FxString(const char*, unsigned); ~FxString(); int unk0[3]; };
struct FxParameter { FxName name; float value; FxParameter(const char* s, float v) : name(s), value(v) {} };
struct FxArrayNames { int* p; int capacity, count; FxArrayNames() : p(0), capacity(0), count(0) {} ~FxArrayNames(); void FUN_00A109D0(const FxParameter&); };
class FxLinkFn { public: FxLinkFn(); virtual ~FxLinkFn(); char pad4[0x20]; };
class FxSqrtLinkFn : public FxLinkFn { public: FxSqrtLinkFn(); virtual ~FxSqrtLinkFn(); void FUN_00A12D10(const FxName&); FxString unk24; FxArrayNames unk30; };
// Initializes the square root link function and its parameter.
// FUNCTION: 0x00A11DA0
FxSqrtLinkFn::FxSqrtLinkFn() : unk24(" y = a * sqrt( x ) ", -1) {
 { FxName name("square root"); FUN_00A12D10(name); }
 unk30.FUN_00A109D0(FxParameter("a", 1.0f));
}
} }


