extern char DAT_00B51770[];
struct DateValue { double FUN_00983A20(void*); };
struct DateData { char pad[0x48]; __int64 time; int millis; void FUN_009C0D50(); };
struct DateArg {
 int pad0[2]; int* date; int padC[3]; void* env; int count;
 bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); DateValue* FUN_00983430(unsigned);
};
class GASDateProto { public: static void setMinutes(DateArg*); };
// FUNCTION: 0x009C1A90
void GASDateProto::setMinutes(DateArg* arg) {
 if (!arg->FUN_00982E20(0x22)) { arg->FUN_00982E40(DAT_00B51770, 0, 0); return; }
 DateData* date = arg->date ? (DateData*)(arg->date - 4) : 0;
 if (arg->count >= 1) {
  int value = (int)arg->FUN_00983430(0)->FUN_00983A20(arg->env);
  int delta = (value - (date->millis % 3600000) / 60000) * 60000;
  date->time += delta;
  date->millis += delta;
  date->FUN_009C0D50();
 }
}

