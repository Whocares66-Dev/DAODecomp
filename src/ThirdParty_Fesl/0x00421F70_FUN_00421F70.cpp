namespace Fesl {
class FeslDate {
public:
    virtual void f();
    unsigned char day, month;
    unsigned short year;
    FeslDate() : day(1), month(1), year(1970) {}
};
class FeslDateTime : public FeslDate {
public:
    virtual void f();
    unsigned char hour, minute, second;
    FeslDateTime() : hour(0), minute(0), second(0) {}
};
}
struct Fields { int a,b,c; Fields():a(0),b(0),c(0) {} };
class FeslDateTimeData {
public:
    unsigned char unk00; char pad01[31]; Fields fields; int pad2c; int unk30;
    Fesl::FeslDateTime data;
    FeslDateTimeData();
};
// Initializes date and time fields and resets the surrounding state.
// FUNCTION: 0x00421F70
FeslDateTimeData::FeslDateTimeData() { unk00 = 0; unk30 = 0; }
