namespace OC3Ent { namespace Face {
class FxName { public: FxName(const char*); ~FxName(); int unk0; };
class FxString { public: FxString(const char*, unsigned int); ~FxString(); int unk0[3]; };
struct FxArrayNames { FxName* p; int capacity, count; FxArrayNames() : p(0), capacity(0), count(0) {} ~FxArrayNames(); };
class FxLinkFn { public: FxLinkFn(); virtual ~FxLinkFn(); char pad4[0x20]; };
class FxOneClampLinkFn : public FxLinkFn {
public:
    FxOneClampLinkFn();
    virtual ~FxOneClampLinkFn();
    void FUN_00A12D10(const FxName&);
    FxString unk24;
    FxArrayNames unk30;
};
// Constructs a one-clamp link function and assigns its name.
// FUNCTION: 0x00A12010
FxOneClampLinkFn::FxOneClampLinkFn() : unk24(" y = [1 if x <= 1] or [1 / x if x > 1) ", -1) {
    FxName name("oneclamp");
    FUN_00A12D10(name);
}
} }

