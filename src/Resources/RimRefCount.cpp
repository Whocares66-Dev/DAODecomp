#include "PCH/ResourcesPCH.h"
#include "RimRefCount.h"
#include "ECResMan/ResMan.h"
#include "WStringMap.h"

template __declspec(noinline) int &std::map<ECBase::ECString, int>::operator[](const ECBase::ECString &);

WStringMap<int> g_rimRefCounts(0);

// FUNCTION: 0x00706D50
void RimRefCount::Acquire(void *name)
{
    ECBase::ECString &rimName = *static_cast<ECBase::ECString *>(name);
    if (g_rimRefCounts.map[rimName] == 0)
    {
        ECResMan::Manager()->LoadRim(&rimName, true, 0, 0, 0x50, -1, -1);
    }
    ++g_rimRefCounts.map[rimName];
}

// FUNCTION: 0x00706D90
void RimRefCount::Release(void *name)
{
    const ECBase::ECString &rimName = *static_cast<const ECBase::ECString *>(name);
    if (g_rimRefCounts.map[rimName] > 0)
    {
        --g_rimRefCounts.map[rimName];
        if (g_rimRefCounts.map[rimName] == 0)
        {
            ECResMan::Manager()->ReleaseRim(rimName);
        }
    }
}
