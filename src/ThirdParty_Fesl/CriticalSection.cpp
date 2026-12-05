// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/CriticalSection.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/NetCrit.h"

DirtySDK::NetCrit g_plasmaGlobalCrit;

extern Fesl::GlobalCriticalSection DAT_00BF1DD4;

namespace Fesl
{
CriticalSection::CriticalSection(DirtySDK::NetCrit *c, const char *name) : crit(c)
{
    DirtySDK::NetCritInit(crit, name);
}

GlobalCriticalSection::GlobalCriticalSection() : CriticalSection(&g_plasmaGlobalCrit, "PlasmaGlobalCrit")
{
}

// FUNCTION: 0x0041E810
void CriticalSection::Enter()
{
    DirtySDK::NetCritEnter(crit);
}

// FUNCTION: 0x0041E820
bool CriticalSection::TryEnter()
{
    return DirtySDK::NetCritTry(crit) > 0;
}

// FUNCTION: 0x0041E840
void CriticalSection::Leave()
{
    DirtySDK::NetCritLeave(crit);
}
} // namespace Fesl

// FUNCTION: 0x0041E850
Fesl::CriticalSection *FUN_0041E850()
{
    return &DAT_00BF1DD4;
}

namespace Fesl
{
// FUNCTION: 0x0041E860
void GlobalCriticalSection::Sleep(unsigned long ms)
{
    ::Sleep(ms);
}

// FUNCTION: 0x0041E870
unsigned long GlobalCriticalSection::GetTickCount()
{
    return ::GetTickCount();
}

// FUNCTION: 0x0041E860
void GlobalCriticalSection::Sleep(unsigned long ms)
{
    ::Sleep(ms);
}

// FUNCTION: 0x0041E870
unsigned long GlobalCriticalSection::GetTickCount()
{
    return ::GetTickCount();
}

// FUNCTION: 0x00423D00 Fesl::CriticalSection::`scalar deleting destructor'
CriticalSection::~CriticalSection()
{
    DirtySDK::NetCritKill(crit);
    crit = 0;
}
} // namespace Fesl

// FUNCTION: 0x00ACE470 `dynamic initializer for 'DAT_00BF1DD4''
// FUNCTION: 0x00AD5390 `dynamic atexit destructor for 'DAT_00BF1DD4''
Fesl::GlobalCriticalSection DAT_00BF1DD4;
