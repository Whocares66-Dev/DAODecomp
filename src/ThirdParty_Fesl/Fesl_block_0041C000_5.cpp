#include "Physics/IPhysicsTriggerReport.h"  // verified class header (tools/adopt.py)
#include "Physics/ISimulatable.h"  // verified class header (tools/adopt.py)
#include <windows.h>
#include <string.h>

void operator delete(void*);
typedef void (__thiscall *Callback)(void*, int, int*);
typedef void (__thiscall *Release)(void*);

void __cdecl operator delete(void*);

namespace Physics {

}

extern "C" int __cdecl printf(const char*, ...);
struct FeslBuffer { char pad[0x414]; int error; };
class FeslBufferOwner { public: int unk0; FeslBuffer* unk4; void FUN_00436AE0(unsigned short*); void FUN_00436DE0(char*, int); };
extern void** DAT_00C1D9E0;
typedef int (__thiscall *Size)(void*);
typedef char* (__thiscall *Alloc)(void**, int, int);
typedef void (__thiscall *Free)(void**, char*, int);
typedef void (__thiscall *Insert)(void*, char*, char*);
// Reads pairs of strings and inserts them into the object.

struct FeslInterface {
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual unsigned int unk24();
};

struct FeslObject {
    int unk0;
    FeslInterface* unk4;
    unsigned int FUN_0041E2B0();
};

// Returns the wrapped object's virtual result, or zero when absent.

namespace DirtySDK { void TelemApiUpdate(int value); }
class FUN_0041E520 {
public:
    void Run(int unused);
    int pad0[2];
    int value;
};

namespace DirtySDK { void __cdecl TelemApiControl(void*, int, int, int); }

struct Wrapper {
    int pad0[3];
    void* unk0C;
    int pad10[2];
    int unk18;
    void FUN_0041E530(char param);
};

namespace DirtySDK {
int TelemApiStatus(int id, unsigned tag, int a, int b);
void TelemApiEvent(int id, int a, int b, int c);
}

struct FUN_0041E560 {
    int pad0[3];
    int id;
    int Invoke(int a, int b, int c);
};

namespace DirtySDK {
    void TelemApiControl(int a, unsigned int b, int c, int d);
}

// Performs a telemetry API control and sets the object's state to 2.

struct Interface {
    virtual void unused();
    virtual void send(int, int, const void*);
};
extern void* DAT_00C1DA20;
extern char* __fastcall FUN_00431850(void*);
// Sends connection and local hardware data through the interface.

struct VersionInfo { DWORD size, major, minor, build, platform; DWORD servicePack[32]; WORD spMajor, spMinor, suite; BYTE product, reserved; };
// Identifies the Windows release using version and system metrics.

extern struct {
    char pad0[0xd4];
    struct {
        struct {
            void* unk00;
            int (__thiscall *unk04)(void*, int, int, int);
        } *vtable;
    } *unkD4;
} *DAT_00C1D9E4;

template<class T> __forceinline int Forward(T* p, int a, int b, int c)
{
    if (p)
        return p->vtable->unk04(p, a, b, c);
    return -1;
}

// Forwards three arguments to the interface at offset 0xd4 when present.

// From src/ThirdParty_Fesl/0x0041CBF0_FUN_0041CBF0.cpp
// FUNCTION: 0x0041CBF0
Physics::IPhysicsTriggerReport* Physics::IPhysicsTriggerReport::DeletingDestructor(unsigned char flags) {
    this->IPhysicsTriggerReport::~IPhysicsTriggerReport();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x0041CC50_FUN_0041CC50.cpp
// FUNCTION: 0x0041CC50
Physics::ISimulatable* Physics::ISimulatable::DeletingDestructor(unsigned char flags) {
    this->ISimulatable::~ISimulatable();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x0041D080_FUN_0041D080.cpp
// FUNCTION: 0x0041D080
int __fastcall FUN_0041D080(void* self, void*, FeslBufferOwner* in) {
 unsigned short count = 0;
 in->FUN_00436AE0(&count);
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 void** allocator = DAT_00C1D9E0;
 char* key = ((Alloc*)(*allocator))[7](allocator, ((Size)(*(void***)self)[6])(self), 2);
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 allocator = DAT_00C1D9E0;
 char* value = ((Alloc*)(*allocator))[7](allocator, ((Size)(*(void***)self)[7])(self), 2);
 for (unsigned short i=0; i<count; ++i) {
  in->FUN_00436DE0(key, ((Size)(*(void***)self)[6])(self));
  in->FUN_00436DE0(value, ((Size)(*(void***)self)[7])(self));
  ((Insert)(*(void***)self)[9])(self,key,value);
 }
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 ((Free*)(*DAT_00C1D9E0))[8](DAT_00C1D9E0,key,2);
 if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
 ((Free*)(*DAT_00C1D9E0))[8](DAT_00C1D9E0,value,2);
 return in->unk4->error;
}

// From src/ThirdParty_Fesl/0x0041E2B0_FUN_0041E2B0.cpp
// FUNCTION: 0x0041E2B0
unsigned int FeslObject::FUN_0041E2B0()
{
    if (unk4 != 0)
        return unk4->unk24();
    return 0;
}

// From src/ThirdParty_Fesl/0x0041E430_FUN_0041E430.cpp
// FUNCTION: 0x0041E430
void __fastcall FUN_0041E430(char* self)
{
    int result = -205;
    if (*(char**)(self + 0xe0)) {
        void* p = *(void**)(*(char**)(self + 0xe0) + 0x33c0);
        (*(Callback**)p)[2](p, 0, &result);
        p = *(void**)(self + 0xdc);
        (*(Release**)p)[5](p);
    }
    if (*(char**)(self + 0xf4)) {
        void* p = *(void**)(*(char**)(self + 0xf4) + 0x33c0);
        (*(Callback**)p)[2](p, 0, &result);
        p = *(void**)(self + 0xf0);
        (*(Release**)p)[5](p);
    }
}

// From src/ThirdParty_Fesl/0x0041E520_FUN_0041E520.cpp
// FUNCTION: 0x0041E520
void FUN_0041E520::Run(int unused)
{
    DirtySDK::TelemApiUpdate(this->value);
}

// From src/ThirdParty_Fesl/0x0041E530_FUN_0041E530.cpp
// FUNCTION: 0x0041E530
void Wrapper::FUN_0041E530(char param) {
    if (unk18 == 2)
        DirtySDK::TelemApiControl(unk0C, 0x68616c74, param == 0, 0);
}

// From src/ThirdParty_Fesl/0x0041E560_FUN_0041E560.cpp
// FUNCTION: 0x0041E560
int FUN_0041E560::Invoke(int a, int b, int c)
{
    if (DirtySDK::TelemApiStatus(id, 0x68616c74, 0, 0) == 0) {
        DirtySDK::TelemApiEvent(id, a, b, c);
        return 0;
    }
    return -0x44d;
}

// From src/ThirdParty_Fesl/0x0041E670_FUN_0041E670.cpp
// FUNCTION: 0x0041E670
void __fastcall FUN_0041E670(int param_1)
{
    DirtySDK::TelemApiControl(*reinterpret_cast<int*>(param_1 + 4), 0x68616c74, 0, 0);
    *reinterpret_cast<int*>(param_1 + 8) = 2;
}

// From src/ThirdParty_Fesl/0x0041E6A0_FUN_0041E6A0.cpp
// FUNCTION: 0x0041E6A0
void __fastcall FUN_0041E6A0(Interface* self) {
    int state = *(int*)FUN_00431850(DAT_00C1DA20);
    if (state == 0 || state == 1)
        self->send(0x434f4e4e, 0x45564e53, 0);
    char* data = FUN_00431850(DAT_00C1DA20);
    self->send(0x48445752, 0x4c4f434c, data + 0x44a);
}

// From src/ThirdParty_Fesl/0x0041E700_FUN_0041E700.cpp
// FUNCTION: 0x0041E700
const char* FUN_0041E700() {
    VersionInfo info;
    const char* result = "unknown";
    memset(&info, 0, sizeof(info));
    info.size = sizeof(info);
    if (GetVersionExA((OSVERSIONINFOA*)&info)) {
        if (info.major == 5) {
            if (info.minor != 0) {
                if (info.suite & 0x200) { result = "xp_home"; goto done; }
                if (info.product == 1) { result = "xp_pro"; goto done; }
                if (GetSystemMetrics(0x57)) { result = "xp_media"; goto done; }
            }
        } else if (info.major == 6) result = "vista";
    }
done:
    return result;
}

// From src/ThirdParty_Fesl/0x0041E7B0_FUN_0041E7B0.cpp
// FUNCTION: 0x0041E7B0
int FUN_0041E7B0(int a, int b, int c)
{
    return Forward(DAT_00C1D9E4->unkD4, a, b, c);
}
