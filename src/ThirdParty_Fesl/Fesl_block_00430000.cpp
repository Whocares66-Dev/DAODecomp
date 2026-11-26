#include <stdlib.h>
#include <stdio.h>
#include "Physics/IPhysicsTriggerReport.h"  // verified class header (tools/adopt.py)
#include "Physics/ISimulatable.h"  // verified class header (tools/adopt.py)
#include <string.h>

void operator delete(void*);

struct ServiceHubImpl;
struct TitleParameters { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual int f12(); };
struct Provider { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual TitleParameters* f5(); };
extern Provider* DAT_00C1DA08;
struct FeslAllocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void* alloc(int,int); };
extern FeslAllocator* DAT_00C1D9E0;
struct FeslObject { virtual void f0(); virtual void f1(void*); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(int); };
FeslObject* FUN_00426D60(int);
void* FUN_00428400(int);
extern int DAT_00BF1DDC;
struct TransactorImpl { char pad[0x24]; FeslObject* unk24; void* unk28; TransactorImpl(ServiceHubImpl*); };
struct ServiceHubImpl { char pad0[4]; void* unk4; void* services[16]; char pad48[0x94]; FeslObject* unkDC; TransactorImpl* unkE0; void FUN_00430000(); };
// Initializes the transactor and registers its service interfaces.

struct Param { int unk0; };
class Owner {
public:
    char pad0[0x10];
    int unk10;
    Param* FUN_00425020(int);
    Param* FUN_0042FC80();
    bool FUN_00424CE0(void*, Param*);
    void FUN_00425060(Param*);
    bool FUN_004303C0(void*, int);
};
// Finds or acquires an entry and processes it.

struct Item { unsigned identifier; int unk4; char pad8[0x48]; unsigned unk50; int unk54; int unk58; };
struct Request { char pad0[0x1c]; int unk1c; int unk20; unsigned unk24; int unk28; };
struct Clock; struct ClockVtable { void* f0; void* f4; unsigned (__thiscall *time)(Clock*); }; struct Clock { ClockVtable* vtable; };
struct Handler { virtual void f0(); virtual int get(); };
struct Service { virtual void f0(); virtual void add(Request*, unsigned); virtual void f8(); virtual void fc(); virtual void f10(); virtual int make(int, Request*); virtual int start(Request*, int, int); };
struct FeslLogger; struct LoggerVtable { void* pad[9]; int (__thiscall *send)(FeslLogger*, Request*, int); }; struct FeslLogger { LoggerVtable* vtable; };
extern Clock PTR_PTR_00bf1dd4;
extern FeslLogger* PTR_DAT_00bf1dec;
extern int DAT_00c1d9e4;
extern unsigned DAT_00c1da1c;
extern void* DAT_00c1da18;
extern "C" void* DAT_00ae16d4[];
void __cdecl FUN_00ad5350();
struct Manager { char pad0[0x1c]; unsigned unk1c; int unk20; int unk24; Service* unk28; char pad2c[0x3394]; Handler* unk33c0; Item* FUN_0042FC80(); int FUN_0042FB90(Request*, const char*); int FUN_00430720(Request*); };
// Starts a request and records its transaction and deadline.

void __cdecl operator delete(void*);

namespace Physics {

}

struct FUN_0041FDE0_context {
    bool FUN_0041FDE0(const char*, char*, int);
    __int64 FUN_00424630(const char*, int, int);
};
struct FUN_00431280_context {
    FUN_0041FDE0_context* unk0;
    char unk4[128];
    int unk84;
    __int64 unk88;
    char unk90[1024];
    char unk490[128];
    FUN_00431280_context(FUN_0041FDE0_context*);
};
// Reads login-related fields from the supplied message.

struct Buffer {
    char data[0x440];
    char* Copy(const char* source);
};

// Copies the first 0x400 bytes and then the trailing 0x40-byte region.

namespace Fesl {
struct FeslDate { int unk4, unk8, unkC; FeslDate(); };
}
struct Thing { int pad0[0x148 / 4]; Fesl::FeslDate date; Thing(); };

class FeslTextOwner {
public:
    int pad[0x49];
    void SetText(const char* s);
};
char* __cdecl strncpy(char* dst, const char* src, size_t count);

namespace Fesl {
class Allocator {
public:
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6();
 virtual void* Alloc(unsigned, int); virtual void Free(void*, int);
 static Allocator* GetInstance();
};
}
struct Data { char pad[0x40]; char** unk40; int unk44; void FUN_00431710(const char** strings, int count); };
// Frees existing strings and copies up to four input strings.

// From src/ThirdParty_Fesl/0x00430000_FUN_00430000.cpp
// FUNCTION: 0x00430000
void ServiceHubImpl::FUN_00430000() {
 if (unk4) return;
 unk4 = FUN_00428400((int)this);
 unkDC = FUN_00426D60(DAT_00C1DA08->f5()->f12());
 unkDC->f6(0);
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 void* mem = DAT_00C1D9E0 ? DAT_00C1D9E0->alloc(0x36d0,0) : malloc(0x36d0);
 TransactorImpl* p = mem ? &((TransactorImpl*)mem)->TransactorImpl::TransactorImpl(this) : 0;
 unkE0 = p;
 unkDC->f1(p ? (char*)p + 4 : 0);
 unkE0->unk24 = unkDC;
 unkE0->unk28 = &DAT_00BF1DDC;
 void* service = unkE0 ? (char*)unkE0 + 8 : 0;
 for (int i=0; i<16; ++i) { if (!services[i]) { services[i] = service; return; } }
}

// From src/ThirdParty_Fesl/0x004303C0_FUN_004303C0.cpp
// FUNCTION: 0x004303C0
bool Owner::FUN_004303C0(void* arg, int key)
{
    Param* entry;
    if (key)
        entry = FUN_00425020(key);
    else if (unk10)
        entry = FUN_00425020(unk10);
    else {
        entry = FUN_0042FC80();
        if (entry) unk10 = entry->unk0;
    }
    if (entry) { if (FUN_00424CE0(arg, entry)) FUN_00425060(entry); return true; } return false;
}

// From src/ThirdParty_Fesl/0x00430720_FUN_00430720.cpp
// FUNCTION: 0x00430720
int Manager::FUN_00430720(Request* req) {
 if (req->unk20) return -103;
 int kind = req->unk28;
 if (kind != unk33c0->get()) return -105;
 Item* item = FUN_0042FC80();
 unsigned deadline = PTR_PTR_00bf1dd4.vtable->time(&PTR_PTR_00bf1dd4) + 10000;
 item->unk50 = deadline;
 if (!unk1c || deadline < unk1c) unk1c = deadline;
 item->unk4 = 1;
 unk28->add(req, item->identifier);
 req->unk24 = item->identifier;
 req->unk1c = unk28->start(req, 1, 0);
 volatile int result = 0;
 if (!(DAT_00c1da1c & 1)) { DAT_00c1da1c |= 1; DAT_00c1da18 = DAT_00ae16d4; atexit(FUN_00ad5350); }
 FeslLogger* log = PTR_DAT_00bf1dec;
 int (__thiscall **send)(FeslLogger*, Request*, int) = &log->vtable->send;
 int value = unk28->make(DAT_00c1d9e4, req);
 item->unk58 = (*send)(log, req, value);
 if (!item->unk58) return FUN_0042FB90(req, "->O");
 ++unk20;
 return result;
}

// From src/ThirdParty_Fesl/0x00431160_FUN_00431160.cpp
// FUNCTION: 0x00431160
Physics::IPhysicsTriggerReport* Physics::IPhysicsTriggerReport::DeletingDestructor(unsigned char flags) {
    this->IPhysicsTriggerReport::~IPhysicsTriggerReport();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x004311A0_FUN_004311A0.cpp
// FUNCTION: 0x004311A0
Physics::ISimulatable* Physics::ISimulatable::DeletingDestructor(unsigned char flags) {
    this->ISimulatable::~ISimulatable();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x004311F0_FUN_004311F0.cpp
// FUNCTION: 0x004311F0
void* __fastcall FUN_004311F0(char* self, void*, const char* other) {
    const char* src = other + 4;
    char* dst = self + 4;
    if (src == 0) *dst = 0; else strncpy(dst, src, 0x80);
    src = other + 0x84;
    dst = self + 0x84;
    if (src == 0) *dst = 0; else strncpy(dst, src, 0x20);
    src = other + 0xa4;
    dst = self + 0xa4;
    if (src == 0) *dst = 0; else strncpy(dst, src, 0x400);
    self[0x4a4] = other[0x4a4];
    return self;
}

// From src/ThirdParty_Fesl/0x00431280_FUN_00431280.cpp
// FUNCTION: 0x00431280
FUN_00431280_context::FUN_00431280_context(FUN_0041FDE0_context* p) {
    unk0 = p;
    unk0->FUN_0041FDE0("lkey", unk4, 128);
    unk88 = unk0->FUN_00424630("userId", 0, 0);
    if (!unk0->FUN_0041FDE0("encryptedLoginInfo", unk90, 1024)) unk90[0] = 0;
    unk0->FUN_0041FDE0("nuid", unk490, 128);
}

// From src/ThirdParty_Fesl/0x00431300_FUN_00431300.cpp
// FUNCTION: 0x00431300
char* Buffer::Copy(const char* source)
{
    if (source == 0) {
        data[0] = 0;
    } else {
        strncpy(data, source, 0x400);
    }

    const char* tail = (const char*)((unsigned int)source + 0x400);
    char* destination = data + 0x400;
    if (tail == 0) {
        *destination = 0;
        return data;
    }

    strncpy(destination, tail, 0x40);
    return data;
}

// From src/ThirdParty_Fesl/0x00431350_FUN_00431350.cpp
// FUNCTION: 0x00431350
Thing::Thing() {
    Thing* p = this;
    unsigned char* b = (unsigned char*)p;
    b[0x33c] = 0; b[0x33d] = 0; b[0] = 0; b[0x80] = 0;
    b[0xa0] = 0; b[0x120] = 0; b[0x124] = 0; b[0x128] = 0;
    b[0x150] = 0; b[0x183] = 0; b[0x1b6] = 0; b[0x236] = 0;
    b[0x2b6] = 0; b[0x2f6] = 0;
    *(int*)(b + 0x338) = 1;
}

// From src/ThirdParty_Fesl/0x004316E0_FUN_004316E0.cpp
// FUNCTION: 0x004316E0
void FeslTextOwner::SetText(const char* s)
{
    char* dst = (char*)((int)this + 0x124);
    if (s == 0) {
        *dst = '\0';
        return;
    }
    strncpy(dst, s, 4);
}

// From src/ThirdParty_Fesl/0x00431710_FUN_00431710.cpp
// FUNCTION: 0x00431710
void Data::FUN_00431710(const char** strings, int count) {
 Data* self=this;
 int i=0; int zero=i;
 if (self->unk44 > i) {
  for (int j=i;j<self->unk44;++j) Fesl::Allocator::GetInstance()->Free(self->unk40[j],zero);
  Fesl::Allocator::GetInstance()->Free(self->unk40,2);
  self->unk40=(char**)zero; self->unk44=zero;
 }
 if (count>i) {
  if (count>4) count=4;
  self->unk40=(char**)Fesl::Allocator::GetInstance()->Alloc(count*4,zero);
  for (;i<count;++i) {
   const char* s=strings[i]; char* p;
   if (!s) p=0; else { unsigned len=(unsigned)strlen(s); p=(char*)Fesl::Allocator::GetInstance()->Alloc(len+1,0); strcpy(p,s); }
   self->unk40[i]=p;
  }
  self->unk44=count;
 }
}

// From src/ThirdParty_Fesl/0x00431810_FUN_00431810.cpp
// FUNCTION: 0x00431810
unsigned int __fastcall FUN_00431810(void* param_1) {
    void* value = *(void**)((char*)param_1 + 4);
    if (value == 0) return 0;
    return *(unsigned int*)((char*)value + 0x130);
}
