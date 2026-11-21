#pragma pack(push, 4)
struct DateValue { unsigned char type; unsigned char pad[3]; double value; void FUN_00983360(); };
#pragma pack(pop)
extern char DAT_00B51770[];
extern int DAT_00B53618[2][12];
struct DateArg { int pad0; DateValue* result; int* date; bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); };
class GASDateProto { public: static void getUTCMonth(DateArg*); };
// FUNCTION: 0x009C1C50
void GASDateProto::getUTCMonth(DateArg* arg) {
    if (!arg->FUN_00982E20(0x22)) { arg->FUN_00982E40(DAT_00B51770, 0, 0); return; }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    int year = p[15];
    int month = 0;
    int rem = year % 4;
    int day = p[16];
    for (; month < 12; ++month) {
        int leap = rem == 0 && (year % 100 != 0 || year % 400 == 0);
        if (day < DAT_00B53618[(unsigned char)leap][month]) {
            DateValue* result = arg->result;
            if (result->type >= 5) result->FUN_00983360();
            result->type = 3;
            result->value = (double)month;
            return;
        }
    }
    DateValue* result = arg->result;
    if (result->type >= 5) result->FUN_00983360();
    result->type = 3;
    result->value = -1.0;
}



