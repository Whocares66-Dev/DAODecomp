// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/CriticalSection.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/NetCrit.h"

static DirtySDK::NetCrit s_plasmaGlobalCrit;

namespace Fesl
{
GlobalCriticalSection::GlobalCriticalSection()
{
    crit = &s_plasmaGlobalCrit;
    DirtySDK::NetCritInit(crit, "PlasmaGlobalCrit");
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

// FUNCTION: 0x00423D00 Fesl::CriticalSection::`scalar deleting destructor'
CriticalSection::~CriticalSection()
{
    DirtySDK::NetCritKill(crit);
    crit = 0;
}
} // namespace Fesl

Fesl::GlobalCriticalSection DAT_00BF1DD4;
