#include <string.h>
extern const char* PTR_DAT_00bf1084;
namespace Fesl {
class FeslDateData {
public:
 FeslDateData() : day(1), month(1), year(1970), hour(0), minute(0), second(0) {}
 unsigned char day, month;
 unsigned short year;
 unsigned char hour, minute, second;
};
class FeslDateTime : public FeslDateData {
public:
 virtual ~FeslDateTime();
 FeslDateTime() {}
};
}
struct FeslText { char text[32]; int a,b; __forceinline void init(const char* s) { if (!s) text[0]=0; else strncpy(text,s,32); a=0; b=0; } };
struct FeslRecord {
 int a,b,c; char pad0[4]; char text1[32]; char text2[32];
 Fesl::FeslDateTime date1, date2; int unk68, unk6c; FeslText text3;
};
// Initializes the record and its two date values.
// FUNCTION: 0x004221B0
FeslRecord* __fastcall FUN_004221B0(FeslRecord* p) {
 p->a=0; p->b=0; p->c=0;
 p->date1.Fesl::FeslDateTime::FeslDateTime();
 p->date2.Fesl::FeslDateTime::FeslDateTime();
 p->date2.hour=0; p->date2.minute=0; p->date2.second=0;
 p->text3.init(PTR_DAT_00bf1084); p->text1[0]=0; p->text2[0]=0; p->unk68=0;
 return p;
}


