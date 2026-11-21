extern char DAT_00B51770[];
extern int DAT_00B53614[];
extern int DAT_00B53618[];
bool __fastcall FUN_009C0C00(int);
struct DateValue { unsigned char type; char pad[3]; double value; double FUN_00983A20(void*); void FUN_00983360(); };
struct DateData { char pad[0x48]; __int64 base; int ms; int year; int day; };
struct DateArg { int pad0; DateValue* result; int* date; int padC[3]; void* env; int count; bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); DateValue* FUN_00983430(unsigned); };
class GASDateProto { public: static void getDate(DateArg*); static void setMonth(DateArg*); };
// FUNCTION: 0x009C1760
void GASDateProto::setMonth(DateArg* arg) {
 if (!arg->FUN_00982E20(0x22)) { arg->FUN_00982E40(DAT_00B51770,0,0); return; }
 DateData* date = arg->date ? (DateData*)(arg->date - 4) : 0;
 if (arg->count >= 1) {
  int start;
  int month = (int)arg->FUN_00983430(0)->FUN_00983A20(arg->env);
  getDate(arg);
  int day = (int)arg->result->FUN_00983A20(arg->env);
  int old = date->day;
  start = 0;
  if (month > 0) start = DAT_00B53614[month + FUN_009C0C00(date->year)*12];
  int length = DAT_00B53618[month + FUN_009C0C00(date->year)*12] - start;
  if (day > length) day = length;
  date->day = day + start - 1;
  date->base += (__int64)(date->day - old) * 86400000;
  DateValue* result = arg->result;
  result->FUN_00983360();
  result->type = 0;
 }
}


