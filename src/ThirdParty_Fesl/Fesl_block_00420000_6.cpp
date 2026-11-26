#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "Physics/IPhysicsTriggerReport.h"  // verified class header (tools/adopt.py)

struct FeslAllocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void* alloc(unsigned, int); };
extern FeslAllocator* DAT_00C1D9E0;
// Allocates and clears an array with a trailing sentinel.

struct TagSource { int FUN_0041FC40(char* buffer); };
struct FeslContext {
    TagSource* source;
    int index;
    unsigned char Read(char* out, int size);
};
namespace DirtySDK { void TagFieldGetString(int field, char* out, int size, const char* name); }

extern int sprintf(char*, const char*, ...);

struct TagInput {
    int FUN_0041FC40(char* key);
};
struct TagStore {
    TagInput* data;
    int index;
    bool FUN_00421B20(char* out, int size);
};
namespace DirtySDK { void TagFieldGetString(int field, char* out, int size, const char* name); }
extern const char DAT_00ADFF52[];
extern const char DAT_00AE2AAC[];

namespace Fesl {
class FeslDate {
public:
    virtual void f();
    unsigned char day, month;
    unsigned short year;
    FeslDate() : day(1), month(1), year(1970) {}
};
class FeslDateTime : public FeslDate {
public:
    virtual void f();
    unsigned char hour, minute, second;
    FeslDateTime() : hour(0), minute(0), second(0) {}
};
}
struct Fields { int a,b,c; Fields():a(0),b(0),c(0) {} };
class FeslDateTimeData {
public:
    unsigned char unk00; char pad01[31]; Fields fields; int pad2c; int unk30;
    Fesl::FeslDateTime data;
    FeslDateTimeData();
};
// Initializes date and time fields and resets the surrounding state.

struct FeslDateTime {
    unsigned char unk00;
    unsigned char pad01[31];
    int unk20;
    int vftablePtr;
    unsigned char yearFlag;
    unsigned char monthFlag;
    unsigned short year;
    unsigned char day;
    unsigned char hour;
    unsigned char minute;
    FeslDateTime();
};

void __cdecl operator delete(void*);

namespace Physics {

}

namespace DirtySDK { void TagFieldGetString(int, char*, int, const char*); }
struct TagFieldOwner { int pad[0x12]; int FUN_0041FC40(const char*); };
struct FeslTagReader {
    char pad0[8];
    char suffix[0x20];
    char prefix[0x20];
    TagFieldOwner* owner;
    bool FUN_00422500(const char* key, char* out, int size, bool raw);
};

// Looks up a tag by key (optionally prefixed/suffixed) and copies its string value to out, or clears out.

struct FeslCallback {
    void (__cdecl *invoke)(FeslCallback*, int, int);
    int unk24;
    void (__cdecl *fallback)(int, int);
};
__forceinline void Dispatch(FeslCallback* callback, int value, int context) {
    if (callback->invoke)
        callback->invoke(callback, value, context);
    else if (callback->fallback)
        callback->fallback(value, context);
}
// Invokes the registered callback with its context, if present.

struct FeslDate {
    int FUN_0041DD20(FeslDate* originalThis);
    bool vfunction5(FeslDate* value);
};

struct Buffer { int data[25]; };
// Splits a slash-prefixed path into three fixed-size components.

struct FeslObject { int FUN_0041FC40(const char* name); };
namespace DirtySDK { int TagFieldGetNumber(int value, int defaultValue); }
struct StatIter {
    FeslObject* field;
    int value;
    int unk8;
    StatIter* FUN_004233C0(FeslObject* field);
};

struct Object48 { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(); virtual void f40(); virtual void f44(); virtual bool f48(); };
struct ObjectGlobal { virtual void f00(); virtual void f04(); virtual void f08(); virtual Object48* f0c(); };
extern ObjectGlobal* DAT_00c1da08;
struct ObjectCallback { virtual void f00(); virtual void f04(); virtual void f08(int, int*); };
struct ObjectOwner { char pad[0x33c0]; ObjectCallback* unk33c0; };
struct ObjectConnection { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual int f10(void*, int); };
typedef struct { char pad[0xdc]; ObjectConnection* unkDC; ObjectOwner* unkE0; int unkE4; int unkE8; short unkEC; void FUN_00423460(short, int); } Unknown;
// Stores connection details and reports the connection result.

// From src/ThirdParty_Fesl/0x004214A0_FUN_004214A0.cpp
// FUNCTION: 0x004214A0
void* __stdcall FUN_004214A0(unsigned n) {
 unsigned count = n * 4;
 unsigned size = count + 4;
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 void* p;
 if (DAT_00C1D9E0) p = DAT_00C1D9E0->alloc(size, 0);
 else p = malloc(size);
 memset(p, 0, count);
 ((int*)p)[n] = -1;
 return p;
}

// From src/ThirdParty_Fesl/0x00421A70_FUN_00421A70.cpp
// FUNCTION: 0x00421A70
unsigned char FeslContext::Read(char* out, int size) {
    int local[16];
    sprintf((char*)local, "names.%d", index);
    int field = source->FUN_0041FC40((char*)local);
    if (field != 0) {
        DirtySDK::TagFieldGetString(field, out, size, (const char*)0x00ADFF52);
        index++;
        return 1;
    }
    *out = 0;
    return 0;
}

// From src/ThirdParty_Fesl/0x00421B20_FUN_00421B20.cpp
// FUNCTION: 0x00421B20
bool TagStore::FUN_00421B20(char* out, int size) {
    int local[16];
    sprintf((char*)local, DAT_00AE2AAC, index);
    int field = data->FUN_0041FC40((char*)local);
    if (field != 0) {
        DirtySDK::TagFieldGetString(field, out, size, DAT_00ADFF52);
        index++;
        return 1;
    }
    *out = 0;
    return 0;
}

// From src/ThirdParty_Fesl/0x00421F70_FUN_00421F70.cpp
// FUNCTION: 0x00421F70
FeslDateTimeData::FeslDateTimeData() { unk00 = 0; unk30 = 0; }

// From src/ThirdParty_Fesl/0x00422280_FUN_00422280.cpp
// FUNCTION: 0x00422280
FeslDateTime::FeslDateTime() {
    yearFlag = 1;
    monthFlag = 1;
    year = 0x7b2;
    vftablePtr = 0xae8988;
    day = 0;
    hour = 0;
    minute = 0;
    unk00 = 0;
    unk20 = 0;
}

// From src/ThirdParty_Fesl/0x00422490_FUN_00422490.cpp
// FUNCTION: 0x00422490
Physics::IPhysicsTriggerReport* Physics::IPhysicsTriggerReport::DeletingDestructor(unsigned char flags) {
    this->IPhysicsTriggerReport::~IPhysicsTriggerReport();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x00422500_FUN_00422500.cpp
// FUNCTION: 0x00422500
bool FeslTagReader::FUN_00422500(const char* key, char* out, int size, bool raw)
{
    int buf[32];
    if (!raw)
        _snprintf((char*)buf, 128, "%s%s%s", prefix, key, suffix);
    int f = owner->FUN_0041FC40(raw ? key : (const char*)buf);
    if (f != 0) {
        DirtySDK::TagFieldGetString(f, out, size, "");
        return true;
    }
    *out = 0;
    return false;
}

// From src/ThirdParty_Fesl/0x00422640_FUN_00422640.cpp
// FUNCTION: 0x00422640
void __fastcall FUN_00422640(char* self, int, int value)
{
    Dispatch((FeslCallback*)(self + 0x20), value, *(int*)(self + 0x3c));
}

// From src/ThirdParty_Fesl/0x00422B60_FUN_00422B60.cpp
// FUNCTION: 0x00422B60
bool FeslDate::vfunction5(FeslDate* value) {
    int result = value->FUN_0041DD20(this);
    return result == 0;
}

// From src/ThirdParty_Fesl/0x00422E30_FUN_00422E30.cpp
// FUNCTION: 0x00422E30
void __fastcall FUN_00422E30(char* self, void*, const char* path) {
    Buffer buffer;
    if (!path) return;
    if (*path != '/') {
        if (!*path) { self[0] = 0; self[33] = 0; self[66] = 0; }
        return;
    }
    strncpy((char*)&buffer, path, 100);
    char* a = strtok((char*)&buffer, "/");
    if (!a) a = "";
    char* b = strtok(0, "/");
    if (!b) b = "";
    char* c = strtok(0, "/");
    if (!c) c = "";
    if (!a) self[0] = 0; else strncpy(self, a, 33);
    char* d = self + 33;
    if (!b) *d = 0; else strncpy(d, b, 33);
    d = self + 66;
    if (!c) *d = 0; else strncpy(d, c, 33);
}

// From src/ThirdParty_Fesl/0x004233C0_FUN_004233C0.cpp
// FUNCTION: 0x004233C0
StatIter* StatIter::FUN_004233C0(FeslObject* field) {
    this->field = field;
    this->unk8 = 0;
    int v = field->FUN_0041FC40("stats.[]");
    int result;
    if (v) {
        result = DirtySDK::TagFieldGetNumber(v, 0);
    } else {
        result = 0;
    }
    this->value = result;
    return this;
}

// From src/ThirdParty_Fesl/0x00423460_FUN_00423460.cpp
// FUNCTION: 0x00423460
void Unknown::FUN_00423460(short a, int b) {
 if (b) {
  unkE8 = b; unkEC = a;
  unkE0->unk33c0->f08(2, 0);
  *(bool*)&b = !DAT_00c1da08->f0c()->f48();
  int result = unkDC->f10(&unkE4, b);
  if (!result) return;
  b = result;
 } else b = -203;
 unkE0->unk33c0->f08(0, &b);
}
