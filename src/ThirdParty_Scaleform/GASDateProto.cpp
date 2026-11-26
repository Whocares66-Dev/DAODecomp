#include <intrin.h>
#include <stddef.h>
#include "GASObjectInterface.h"

#pragma pack(push, 4)
struct ValueSlot {
    unsigned char tag;   // +0
    unsigned char pad1[3];
    double num;          // +4 (packed: the double is 4-byte aligned)
    void FUN_00983360(); // releases the old contents when tag >= 5
};
#pragma pack(pop)

struct Holder {
    int unk0;
    ValueSlot* value;    // +4
    char* obj;           // +8
    bool FUN_00982E20(int value);
    void FUN_00982E40(const char* name, int a, int b);
};

// Stores the number held at obj's +0x30 (int64, converted to double) into the value slot, tagged as a number.

#pragma pack(push, 4)
struct DateValue {
    unsigned char type;
    unsigned char pad[3];
    double value;
    void FUN_00983360();
    double FUN_009833D0(void*);
    int FUN_009838A0(void*);
};
#pragma pack(pop)

struct RefObj {
    char* text;
    int a, b;
    volatile int refs;
    void FUN_009802B0();
};
struct FUN_009804B0Receiver {
    RefObj* FUN_009804B0(const char*);
};
struct GASStringContext {
    char pad[0x23c];
    FUN_009804B0Receiver receiver;
};
struct Env {
    char pad[0x78];
    GASStringContext* context;
};
struct GASDate {
    void FUN_009C0E00(__int64);
};
struct DateData {
    char pad[0x48];
    union {
        __int64 base;
        __int64 time;
    };
    union {
        int ms;
        int millis;
    };
    int year;
    int day;
    void FUN_009C0D50();
};
struct GDateTime {
    char pad[0x30];
    __int64 base;
    int ms;
    int year;
    int day;
    void FUN_009C0CA0();
};

extern char DAT_00B51770[];
extern const char* DAT_00C1B190[];
extern const char* DAT_00C1B1AC[];
extern int DAT_00B53614[2][12];
extern int DAT_00B53618[2][12];
extern double DAT_00AE75D8;
extern double DAT_00AE99B8;
extern double DAT_00AEA238;
bool __fastcall FUN_009C0C00(int);
int __fastcall FUN_009C0C50(int);
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);

struct DateArg {
    int pad0;
    DateValue* result;
    int* date;
    int padC[3];
    void* env;
    int count;
    bool FUN_00982E20(int);
    void FUN_00982E40(const char*, int, int);
    DateValue* FUN_00983430(unsigned int);
};

class GASDateProto
{
public:
    static void getTimezoneOffset(DateArg* arg);
    static void getMonth(DateArg* arg);
    static void getDate(DateArg* arg);
    static void getDay(DateArg* arg);
    static void getHours(DateArg* arg);
    static void getMinutes(DateArg* arg);
    static void getSeconds(DateArg* arg);
    static void getMilliseconds(DateArg* arg);
    static void getYear(DateArg* arg);
    static void getFullYear(DateArg* arg);
    static void getUTCMonth(DateArg* arg);
    static void getUTCDay(DateArg* arg);
    static void getUTCHours(DateArg* arg);
    static void getUTCMinutes(DateArg* arg);
    static void getUTCSeconds(DateArg* arg);
    static void getUTCMilliseconds(DateArg* arg);
    static void getUTCYear(DateArg* arg);
    static void getUTCFullYear(DateArg* arg);
};

// From src/ThirdParty_Scaleform/0x009C0F50_GASDateProto_getTimezoneOffset.cpp

// FUNCTION: 0x009C0F50
void GASDateProto::getTimezoneOffset(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    DateValue* result = arg->result;
    double offset = (double)(p[23] / -60000);
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = offset;
}

// From src/ThirdParty_Scaleform/0x009C0FD0_GASDateProto_getMonth.cpp
// FUNCTION: 0x009C0FD0
void GASDateProto::getMonth(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    int year = p[21];
    int month = 0;
    int rem = year % 4;
    int day = p[22];
    for (; month < 12; ++month) {
        int leap = rem == 0 && (year % 100 != 0 || year % 400 == 0);
        if (day < DAT_00B53618[(unsigned char)leap][month]) {
            DateValue* result = arg->result;
            if (result->type >= 5)
                result->FUN_00983360();
            result->type = 3;
            result->value = (double)month;
            return;
        }
    }
    DateValue* result = arg->result;
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = -1.0;
}

// From src/ThirdParty_Scaleform/0x009C10D0_GASDateProto_getDate.cpp
// FUNCTION: 0x009C10D0
void GASDateProto::getDate(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    int year = p[21];
    unsigned char leap = FUN_009C0C00(year);
    int day = p[22];
    if (day < DAT_00B53618[leap][0]) {
        DateValue* result = arg->result;
        double value = (double)(day + 1);
        if (result->type >= 5)
            result->FUN_00983360();
        result->type = 3;
        result->value = value;
        return;
    }
    int month = 1;
    int rem = year % 4;
    for (; month < 12; ++month) {
        int l = rem == 0 && (year % 100 != 0 || year % 400 == 0);
        if (day < DAT_00B53618[(unsigned char)l][month]) {
            day -= DAT_00B53614[leap][month];
            _ReadWriteBarrier();
            DateValue* result = arg->result;
            double value = (double)(day + 1);
            if (result->type >= 5)
                result->FUN_00983360();
            result->type = 3;
            result->value = value;
            return;
        }
    }
    DateValue* result = arg->result;
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = -1.0;
}

// From src/ThirdParty_Scaleform/0x009C1220_GASDateProto_getDay.cpp
// FUNCTION: 0x009C1220
void GASDateProto::getDay(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    int days = (int)(*(__int64*)(p + 18) / 86400000);
    double day = (double)((days + 4) % 7);
    DateValue* result = arg->result;
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = day;
}

// From src/ThirdParty_Scaleform/0x009C1310_GASDateProto_getHours.cpp
// FUNCTION: 0x009C1310
void GASDateProto::getHours(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    double hours = (double)(p[20] / 3600000);
    DateValue* result = arg->result;
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = hours;
}

// From src/ThirdParty_Scaleform/0x009C1390_GASDateProto_getMinutes.cpp
// FUNCTION: 0x009C1390
void GASDateProto::getMinutes(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    DateValue* result = arg->result;
    double minutes = (double)((p[20] % 3600000) / 60000);
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = minutes;
}

// From src/ThirdParty_Scaleform/0x009C1410_GASDateProto_getSeconds.cpp
// FUNCTION: 0x009C1410
void GASDateProto::getSeconds(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    double seconds = (double)((p[20] % 60000) / 1000);
    DateValue* result = arg->result;
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = seconds;
}

// From src/ThirdParty_Scaleform/0x009C1490_GASDateProto_getMilliseconds.cpp
// FUNCTION: 0x009C1490
void GASDateProto::getMilliseconds(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    double milliseconds = (double)(p[20] % 1000);
    DateValue* result = arg->result;
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = milliseconds;
}

// From src/ThirdParty_Scaleform/0x009C1500_GASDateProto_getYear.cpp
// FUNCTION: 0x009C1500
void GASDateProto::getYear(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    double year = (double)(p[21] - 1900);
    DateValue* result = arg->result;
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = year;
}

// From src/ThirdParty_Scaleform/0x009C1570_GASDateProto_getFullYear.cpp
// FUNCTION: 0x009C1570
void GASDateProto::getFullYear(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    double year = (double)p[21];
    DateValue* result = arg->result;
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = year;
}

// From src/ThirdParty_Scaleform/0x009C1C50_GASDateProto_getUTCMonth.cpp
// FUNCTION: 0x009C1C50
void GASDateProto::getUTCMonth(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    int year = p[15];
    int month = 0;
    int rem = year % 4;
    int day = p[16];
    for (; month < 12; ++month) {
        int leap = rem == 0 && (year % 100 != 0 || year % 400 == 0);
        if (day < DAT_00B53618[(unsigned char)leap][month]) {
            DateValue* result = arg->result;
            if (result->type >= 5)
                result->FUN_00983360();
            result->type = 3;
            result->value = (double)month;
            return;
        }
    }
    DateValue* result = arg->result;
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = -1.0;
}

// From src/ThirdParty_Scaleform/0x009C1EA0_GASDateProto_getUTCDay.cpp
// FUNCTION: 0x009C1EA0
void GASDateProto::getUTCDay(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    int day = (int)(*(__int64*)(p + 12) / 86400000);
    _ReadWriteBarrier();
    DateValue* result = arg->result;
    double value = (double)((day + 4) % 7);
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = value;
}

// From src/ThirdParty_Scaleform/0x009C1F30_GASDateProto_getUTCHours.cpp
// FUNCTION: 0x009C1F30
void GASDateProto::getUTCHours(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    double hours = (double)(p[14] / 3600000);
    DateValue* result = arg->result;
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = hours;
}

// From src/ThirdParty_Scaleform/0x009C1FB0_GASDateProto_getUTCMinutes.cpp
// FUNCTION: 0x009C1FB0
void GASDateProto::getUTCMinutes(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    int time = p[14];
    int divisor = 3600000;
    _ReadWriteBarrier();
    DateValue* result = arg->result;
    double minutes = (double)((time % divisor) / 60000);
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = minutes;
}

// From src/ThirdParty_Scaleform/0x009C2030_GASDateProto_getUTCSeconds.cpp
// FUNCTION: 0x009C2030
void GASDateProto::getUTCSeconds(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    DateValue* result = arg->result;
    double seconds = (double)((p[14] % 60000) / 1000);
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = seconds;
}

// From src/ThirdParty_Scaleform/0x009C20B0_GASDateProto_getUTCMilliseconds.cpp
// FUNCTION: 0x009C20B0
void GASDateProto::getUTCMilliseconds(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    double value = (double)(p[14] % 1000);
    DateValue* result = arg->result;
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = value;
}

// From src/ThirdParty_Scaleform/0x009C2120_GASDateProto_getUTCYear.cpp
// FUNCTION: 0x009C2120
void GASDateProto::getUTCYear(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    double year = (double)(p[15] - 1900);
    DateValue* result = arg->result;
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = year;
}

// From src/ThirdParty_Scaleform/0x009C2190_GASDateProto_getUTCFullYear.cpp
// FUNCTION: 0x009C2190
void GASDateProto::getUTCFullYear(DateArg* arg)
{
    if (!arg->FUN_00982E20(0x22)) {
        arg->FUN_00982E40(DAT_00B51770, 0, 0);
        return;
    }
    int* p = arg->date ? arg->date - 4 : (int*)0;
    double year = (double)p[15];
    DateValue* result = arg->result;
    if (result->type >= 5)
        result->FUN_00983360();
    result->type = 3;
    result->value = year;
}

// From src/ThirdParty_Scaleform/0x009C12B0_FUN_009C12B0.cpp
// FUNCTION: 0x009C12B0
void FUN_009C12B0(Holder* h)
{
    if (!h->FUN_00982E20(0x22)) {
        h->FUN_00982E40("Date", 0, 0);
        return;
    }
    char* base = h->obj ? h->obj - 0x10 : 0;
    double d = (double)*(__int64*)(base + 0x30);
    ValueSlot* v = h->value;
    if (v->tag >= 5)
        v->FUN_00983360();
    v->tag = 3;
    v->num = d;
}
