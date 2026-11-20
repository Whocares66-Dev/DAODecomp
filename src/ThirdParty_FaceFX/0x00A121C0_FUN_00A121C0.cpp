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
class FxLinkFn { public: FxLinkFn(); virtual ~FxLinkFn(); char pad4[0x1c]; unsigned char unk20; };
class FxCorrectiveLinkFn : public FxLinkFn {
public:
    FxCorrectiveLinkFn();
    virtual ~FxCorrectiveLinkFn();
    void FUN_00A12D10(const FxName&);
    FxString unk24;
    FxConstData unk30;
};
// Constructs a corrective link function: name "corrective", parameter "Correction Factor" = 1.
// FUNCTION: 0x00A121C0
FxCorrectiveLinkFn::FxCorrectiveLinkFn() : unk24(" x corrects for y ", -1) {
    {
        FxName name("corrective");
        FUN_00A12D10(name);
    }
    {
        FxNameValue nv = { FxName("Correction Factor"), 1.0f };
        unk30.FUN_00A109D0(nv);
    }
    unk20 = 1;
}
} }
