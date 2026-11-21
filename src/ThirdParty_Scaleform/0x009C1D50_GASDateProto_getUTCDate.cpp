#include <intrin.h>
#pragma pack(push, 4)
struct Value { unsigned char type; unsigned char pad[3]; double value; void FUN_00983360(); };
#pragma pack(pop)
extern char DAT_00B51770[];
extern int DAT_00B53618[2][12];
extern int DAT_00B53614[2][12];
struct DateArg { int pad0; Value* result; int* date; bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); };
bool __fastcall FUN_009C0C00(int year);
class GASDateProto { public: static void getUTCDate(DateArg*); };
// FUNCTION: 0x009C1D50
void GASDateProto::getUTCDate(DateArg* arg) {
    if (!arg->FUN_00982E20(0x22)) { arg->FUN_00982E40(DAT_00B51770, 0, 0); return; }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    int year = p[15];
    unsigned char leap = FUN_009C0C00(year);
    int day = p[16];
    if (day < DAT_00B53618[leap][0]) {
        Value* result = arg->result;
        double value = (double)(day + 1);
        if (result->type >= 5) result->FUN_00983360();
        result->type = 3; result->value = value;
        return;
    }
    int month = 1;
    int rem = year % 4;
    for (; month < 12; ++month) {
        int isLeap = rem == 0 && (year % 100 != 0 || year % 400 == 0);
        if (day < DAT_00B53618[(unsigned char)isLeap][month]) {
            day -= DAT_00B53614[leap][month];
            _ReadWriteBarrier();
            Value* result = arg->result;
            double value = (double)(day + 1);
            if (result->type >= 5) result->FUN_00983360();
            result->type = 3; result->value = value;
            return;
        }
    }
    Value* result = arg->result;
    if (result->type >= 5) result->FUN_00983360();
    result->type = 3; result->value = -1.0;
}


