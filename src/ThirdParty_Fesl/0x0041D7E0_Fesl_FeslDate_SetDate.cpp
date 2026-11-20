namespace Fesl {
class FeslDate {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    unsigned char unk4;
    unsigned char unk5;
    unsigned short unk6;
    int FUN_0041D510(int day);
    __forceinline int SetMonth(int month) { if (month - 1U <= 11) { unk4=month; return 0; } return -2; }
    __forceinline int SetYear(short year) { if (year >= 1900) { unk6=year; return 0; } return -4; }
    int SetDate(int month, int day, short year);
};
}

// FUNCTION: 0x0041D7E0
int Fesl::FeslDate::SetDate(int month, int day, short year) {
int result=SetMonth(month);
if(result != 0) return result;
result=SetYear(year);
if(result != 0) return result;
return FUN_0041D510(day);
}
