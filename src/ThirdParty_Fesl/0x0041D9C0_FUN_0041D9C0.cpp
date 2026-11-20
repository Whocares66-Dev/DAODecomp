namespace Fesl {
class FeslDateData {
public:
    FeslDateData() { unk4 = 1; unk5 = 1; unk8 = 0; unk6 = 0x7b2; }
    unsigned char unk4, unk5;
    unsigned short unk6;
    unsigned char unk8, unk9, unkA;
};
class FeslDateTime : public FeslDateData {
public:
    FeslDateTime();
    virtual ~FeslDateTime();
};
}
// Initializes the date and time to their default values.
// FUNCTION: 0x0041D9C0
Fesl::FeslDateTime::FeslDateTime() { unk8 = 0; unk9 = 0; unkA = 0; }
