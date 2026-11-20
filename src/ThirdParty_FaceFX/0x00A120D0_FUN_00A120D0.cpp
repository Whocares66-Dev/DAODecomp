namespace OC3Ent { namespace Face {
class FxName { public: FxName(const char*); ~FxName(); int unk0; };
class FxString { public: FxString(const char*, unsigned int); ~FxString(); int unk0[3]; };
struct FxNameValue { FxName name; float value; };
struct FxConstData {
    int p, capacity, count;
    FxConstData() : p(0), capacity(0), count(0) {}
    ~FxConstData();
    void FUN_00A109D0(const FxNameValue&);
};
class FxLinkFn { public: FxLinkFn(); virtual ~FxLinkFn(); char pad4[0x20]; };
class FxConstantLinkFn : public FxLinkFn {
public:
    FxConstantLinkFn();
    virtual ~FxConstantLinkFn();
    void FUN_00A12D10(const FxName&);
    FxString unk24;
    FxConstData unk30;
};
// Constructs a constant link function: name "constant", parameter "c" = 1.
// FUNCTION: 0x00A120D0
FxConstantLinkFn::FxConstantLinkFn() : unk24(" y = c ", -1) {
    {
        FxName name("constant");
        FUN_00A12D10(name);
    }
    {
        FxNameValue nv = { FxName("c"), 1.0f };
        unk30.FUN_00A109D0(nv);
    }
}
} }
