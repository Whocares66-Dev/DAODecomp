#pragma pack(push, 4)
struct DateValue { unsigned char type; unsigned char pad[3]; double value; void FUN_00983360(); };
#pragma pack(pop)
extern char DAT_00B51770[];
struct DateArg {
    int pad0;
    DateValue* result;
    int* date;
    bool FUN_00982E20(int);
    void FUN_00982E40(const char*, int, int);
};
class GASDateProto { public: static void getMilliseconds(DateArg*); };
// FUNCTION: 0x009C1490
void GASDateProto::getMilliseconds(DateArg* arg) {
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    double milliseconds = (double)(p[20] % 1000);
    DateValue* result = arg->result;
    if (result->type >= 5) result->FUN_00983360();
    result->type = 3;
    result->value = milliseconds;
}
