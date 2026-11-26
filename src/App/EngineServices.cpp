#include "EngineServices.h"
#include "Stub.h"
#include "ECFileAccess/Aliases.h"
#include "ECLog.h"
#include "NameSlot.h"
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "BuildVersion.h"  // verified class header (tools/adopt.py)
#include "RandomGenerator.h"  // verified class header (tools/adopt.py)

void* operator new(unsigned int size);

extern EngineServices* g_services;

EngineServices* g_services;

void operator delete(void* p);


// From src/App/0x00401F40_EngineServices_CreateServices.cpp
// FUNCTION: 0x00401F40
bool EngineServices::CreateServices()
{
    g_services = new EngineServices();
    return true;
}

// From src/App/0x004BFF90_EngineServices_GetByte_0xE4.cpp
// FUNCTION: 0x004BFF90
bool EngineServices::GetByte_0xE4()
{
    return unkE4;
}

// From src/App/0x004BFFA0_EngineServices_GetBuildVersion.cpp
// FUNCTION: 0x004BFFA0
int EngineServices::GetBuildVersion()
{
    Stub* p = (Stub*)g_services;
    if (p != 0)
        return ((int)(p->GetDword_0x0()));
    return 0;
}

// From src/App/0x004BFFC0_EngineServices_Get.cpp
// FUNCTION: 0x004BFFC0
void* EngineServices::Get()
{
    return (void*)(g_services);
}

// From src/App/0x004BFFD0_EngineServices_GetLog.cpp
// FUNCTION: 0x004BFFD0
void* EngineServices::GetLog()
{
    if (g_services != 0) {
        return ((Stub*)g_services)->GetDword_0x4();
    }
    return 0;
}

// From src/App/0x004C01A0_EngineServices_EngineServices.cpp
// FUNCTION: 0x004C01A0
EngineServices::~EngineServices()
{
    if (buildVersion != 0) {
        operator delete(buildVersion);
        buildVersion = 0;
    }
    ECLog* l = log;
    if (l != 0) {
        l->~ECLog();
        operator delete(l);
        log = 0;
    }
    ECFileAccess::Aliases* a = aliases;
    if (a != 0) {
        a->Clear();
        operator delete(a);
        aliases = 0;
    }
    for (int i = 0; i < 0x31; ++i) {
        NameSlot* w = names[i];
        if (w != 0) {
            w->text.~ECString();
            operator delete(w);
            names[i] = 0;
        }
    }
    RandomGenerator* r = random;
    if (r != 0) {
        r->~RandomGenerator();
        operator delete(r);
        random = 0;
    }
    Multithreading::Mutex* m = mutex;
    if (m != 0) {
        m->~Mutex();
        operator delete(m);
        mutex = 0;
    }
}
