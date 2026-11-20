extern char DAT_00B51770[];
struct DateValue { double FUN_00983A20(void*); };
struct GDateTime { char pad[0x30]; __int64 base; int ms; void FUN_009C0CA0(); };
struct DateArg {
 int pad0[2]; int* date; int padC[3]; void* env; int count;
 bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); DateValue* FUN_00983430(unsigned);
};
class GASDateProto { public: static void setUTCMinutes(DateArg*); };
// FUNCTION: 0x009C2670
void GASDateProto::setUTCMinutes(DateArg* arg) {
 if (!arg->FUN_00982E20(0x22)) { arg->FUN_00982E40(DAT_00B51770, 0, 0); return; }
 GDateTime* date = arg->date ? (GDateTime*)(arg->date - 4) : 0;
 if (arg->count >= 1) {
  int value = (int)arg->FUN_00983430(0)->FUN_00983A20(arg->env);
  int delta = (value - (date->ms % 3600000) / 60000) * 60000;
  date->base += delta;
  date->ms += delta;
  date->FUN_009C0CA0();
 }
}


