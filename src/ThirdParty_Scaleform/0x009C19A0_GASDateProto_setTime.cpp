extern char DAT_00B51770[];
struct DateValue { double FUN_00983A20(void*); };
struct GASDate { void FUN_009C0E00(__int64); };
struct DateArg {
    int pad0[2];
    int* date;
    int padC[3];
    void* env;
    int count;
    bool FUN_00982E20(int);
    void FUN_00982E40(const char*, int, int);
    DateValue* FUN_00983430(unsigned);
};
class GASDateProto { public: static void setTime(DateArg*); };
// FUNCTION: 0x009C19A0
void GASDateProto::setTime(DateArg* arg) {
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    GASDate* date = arg->date ? (GASDate*)(arg->date - 4) : 0;
    if (arg->count >= 1)
        date->FUN_009C0E00((__int64)arg->FUN_00983430(0)->FUN_00983A20(arg->env));
}
