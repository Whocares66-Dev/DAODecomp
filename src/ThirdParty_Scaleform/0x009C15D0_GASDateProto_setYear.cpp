#include <intrin.h>
extern char DAT_00B51770[];
bool __fastcall FUN_009C0C00(int);
int __fastcall FUN_009C0C50(int);
struct DateValue { double FUN_00983A20(void*); };
struct DateData { char pad[0x48]; __int64 base; int ms; int year; int day; void FUN_009C0D50(); };
struct DateArg { int pad0[2]; int* date; int padC[3]; void* env; int count; bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); DateValue* FUN_00983430(unsigned); };
class GASDateProto { public: static void setYear(DateArg*); };
// FUNCTION: 0x009C15D0
void GASDateProto::setYear(DateArg* arg) {
 if (!arg->FUN_00982E20(0x22)) { arg->FUN_00982E40(DAT_00B51770, 0, 0); return; }
 DateData* date = arg->date ? (DateData*)(arg->date - 4) : 0;
 if (arg->count >= 1) {
  int year = (int)arg->FUN_00983430(0)->FUN_00983A20(arg->env);
  if ((unsigned)year <= 99) year += 1900;
  int day = date->day;
  if (day >= 60) { day -= FUN_009C0C00(date->year); day += FUN_009C0C00(year); _ReadWriteBarrier(); date->day = day; }
  __int64 base = (__int64)(FUN_009C0C50(year) + date->day) * 86400000 + date->ms;
  date->year = year;
  date->base = base;
  date->FUN_009C0D50();
 }
}

