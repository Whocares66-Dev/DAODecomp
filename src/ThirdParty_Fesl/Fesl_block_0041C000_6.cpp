#include "Physics/IPhysicsTriggerReport.h"  // verified class header (tools/adopt.py)
#include "Physics/ISimulatable.h"  // verified class header (tools/adopt.py)
#include <string.h>
#include <stdio.h>

void operator delete(void*);

void __cdecl operator delete(void*);

namespace Physics {

}

namespace Allocator {
typedef struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18();
    virtual void* allocate(unsigned, int);
} Interface;
}
extern Allocator::Interface *DAT_00C1D9E0;
typedef struct {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28();
    int pad04[3];
    void* unk10;
    unsigned unk14;
    void FUN_0041DDF0(unsigned size);
} FUN_0041DDF0_context;
// Resets and allocates a zero-filled buffer with additional capacity.

struct FeslObject {
    int pad[2];
    int entries[16];
    void FUN_0041E2D0(int value);
};

struct FeslThing { void slot0(); void slot1(int, int, const char*); int FUN_0041E5B0(int a, int b, int c); };
struct FeslState { int pad[0x35]; FeslThing* thing; };
extern FeslState* DAT_00C1D9E4;

namespace DirtySDK { void NetCritEnter(void* p); }

namespace DirtySDK {
    int __cdecl NetCritTry(int value);
}

namespace DirtySDK {
    void NetCritLeave(void* crit);
}

struct FeslUnknown {
    virtual void vf0();
    int unk04;
    int pad08[18];
    char unk50[64];
    void FUN_0041E880(const char* text, int value);
};

struct PlasmaLogger {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Print(const char*);
};
extern PlasmaLogger* DAT_00C1D9E8;
extern const char DAT_00AE1CE8[];
struct ServerInfo {
    int pad0[0x114/4];
    int environment;
    int serviceId;
    void SetFeslEnvironmentOverride(int value);
};
// The adjacent server-info dumper identifies the environment and service-ID fields.
// Sets the FESL environment override, warning when a test environment is selected.

struct Source {
    int unk0;
    int unk4;
    unsigned short unk8;
};

class FUN_0041EB00_owner {
public:
    char pad0[0x24];
    int unk24;
    unsigned short unk28;
    void Copy(const Source& source);
};

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x4 / 4];
    int textureLoadWidth;
    int textureLoadHeight;
    void SetTextureLoadSize(int width, int height);
};
}

// From src/ThirdParty_Fesl/0x0041CC10_FUN_0041CC10.cpp
// FUNCTION: 0x0041CC10
Physics::IPhysicsTriggerReport* Physics::IPhysicsTriggerReport::DeletingDestructor(unsigned char flags) {
    this->IPhysicsTriggerReport::~IPhysicsTriggerReport();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x0041CC70_FUN_0041CC70.cpp
// FUNCTION: 0x0041CC70
Physics::ISimulatable* Physics::ISimulatable::DeletingDestructor(unsigned char flags) {
    this->ISimulatable::~ISimulatable();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x0041DDF0_FUN_0041DDF0.cpp
// FUNCTION: 0x0041DDF0
void FUN_0041DDF0_context::FUN_0041DDF0(unsigned size) {
    f28();
    unk14 = (size & ~7) + 128;
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    unk10 = DAT_00C1D9E0->allocate(unk14, 0);
    memset(unk10, 0, unk14);
}

// From src/ThirdParty_Fesl/0x0041E2D0_FUN_0041E2D0.cpp
// FUNCTION: 0x0041E2D0
void FeslObject::FUN_0041E2D0(int value)
{
    int i = 0;
    while (i < 16) {
        if (entries[i] == 0) {
            entries[i] = value;
            return;
        }
        ++i;
    }
}

// From src/ThirdParty_Fesl/0x0041E7E0_FUN_0041E7E0.cpp
// FUNCTION: 0x0041E7E0
int FUN_0041E7E0(int a, int b, int c)
{
    FeslThing* thing = DAT_00C1D9E4->thing;
    if (thing)
        return thing->FUN_0041E5B0(a, b, c);
    return -1;
}

// From src/ThirdParty_Fesl/0x0041E810_FUN_0041E810.cpp
// FUNCTION: 0x0041E810
void __fastcall FUN_0041E810(void* param) {
    DirtySDK::NetCritEnter(*(void**)((char*)param + 4));
}

// From src/ThirdParty_Fesl/0x0041E820_FUN_0041E820.cpp
// FUNCTION: 0x0041E820
bool __fastcall FUN_0041E820(int param_1)
{
    int result = DirtySDK::NetCritTry(*(int*)(param_1 + 4));
    return result > 0;
}

// From src/ThirdParty_Fesl/0x0041E840_FUN_0041E840.cpp
// FUNCTION: 0x0041E840
void __fastcall FUN_0041E840(void* self) {
    DirtySDK::NetCritLeave(*(void**)((char*)self + 4));
}

// From src/ThirdParty_Fesl/0x0041E880_FUN_0041E880.cpp
// FUNCTION: 0x0041E880
void FeslUnknown::FUN_0041E880(const char* text, int value) {
    unk04 = value;
    char* dst = unk50;
    if (text == 0) {
        *dst = 0;
        return;
    }
    strncpy(dst, text, 0x40);
}

// From src/ThirdParty_Fesl/0x0041E910_FUN_0041E910.cpp
// FUNCTION: 0x0041E910
void ServerInfo::SetFeslEnvironmentOverride(int value) {
    environment = value;
    if (value < 0) { environment = 1; goto resetId; }
    if (value <= 2) { serviceId = 0x45410004;
        if (value != 1) DAT_00C1D9E8->Print(DAT_00AE1CE8); return; }
    environment = 1;
resetId:
    serviceId = 0;
}

// From src/ThirdParty_Fesl/0x0041EB00_FUN_0041EB00.cpp
// FUNCTION: 0x0041EB00
void FUN_0041EB00_owner::Copy(const Source& source) {
    unk24 = source.unk4;
    unk28 = source.unk8;
}

// From src/ThirdParty_Fesl/0x0041ECB0_FUN_0041ECB0.cpp
// FUNCTION: 0x0041ECB0
void D3DDriver::D3DGraphicsDriver::SetTextureLoadSize(int width, int height)
{
    textureLoadWidth = width;
    textureLoadHeight = height;
}
