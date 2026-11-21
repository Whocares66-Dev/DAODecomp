extern char DAT_00B51770[];
extern int DAT_00B53618[2][12];
extern int DAT_00B53614[2][12];
__declspec(noinline) bool __fastcall FUN_009C0C00(int y) { return y % 4 == 0 && (y % 100 != 0 || y % 400 == 0); }
struct DateValue { double FUN_00983A20(void*); };
struct GDateTime { char pad[0x30]; __int64 base; int ms; int year; int day; void FUN_009C0CA0(); };
struct DateArg { int pad0[2]; int* date; int padC[3]; void* env; int count; bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); DateValue* FUN_00983430(unsigned); };
class GASDateProto { public: static void setUTCDate(DateArg*); };
// FUNCTION: 0x009C24B0
void GASDateProto::setUTCDate(DateArg* arg) {
 if (!arg->FUN_00982E20(0x22)) { arg->FUN_00982E40(DAT_00B51770,0,0); return; }
 GDateTime* date = arg->date ? (GDateTime*)(arg->date - 4) : 0;
 if (arg->count >= 1) {
  int value = (int)arg->FUN_00983430(0)->FUN_00983A20(arg->env);
  int year = date->year;
  int i = 0;
  int rem = year % 4;
  int day = date->day;
  for (; i < 12; ++i) {
   int leap = rem == 0 && (year % 100 != 0 || year % 400 == 0);
   if (day < DAT_00B53618[(unsigned char)leap][i]) {
    int start = i ? DAT_00B53614[(unsigned char)FUN_009C0C00(year)][i] : 0;
    int delta = start - day + value - 1;
    date->day += delta; date->base += (__int64)delta * 86400000;
    date->FUN_009C0CA0();
    return;
   }
  }
 }
}
