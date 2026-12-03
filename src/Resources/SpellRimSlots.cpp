#include "SpellRimSlots.h"
#include "ECResMan/ResMan.h"
#include "ECResMan.h"
#include "CScriptEvent.h"
#include "FormPackage.h"
#include "FormSlot.h"
#include "ECBase/ECString.h"

#undef Yield

namespace Multithreading
{
void __cdecl Yield();
}

namespace FormPackage
{
extern FormSlot s_slots[9];
}

namespace RimRefCount
{
void __cdecl Release(void *name);
}


// FUNCTION: 0x00706360
void __cdecl SpellRimSlots::Refresh()
{
    unsigned int off = 0;
    do
    {
        void *name = &((char *)FormPackage::s_slots)[off];
        ((char *)FormPackage::s_slots)[off + 0x38] = ECResMan::Manager()->IsRimRegistered(name);
        off += 0x40;
    } while (off < 0x240);
}

// From src/Resources/0x00706390_SpellRimSlots_WaitUntilLoaded.cpp
// FUNCTION: 0x00706390
void __cdecl SpellRimSlots::WaitUntilLoaded(void *name)
{
    ECResMan::ResMan *mgr = ECResMan::Manager();
    while (mgr->GetRimLoadState(name) == 1)
    {
        Multithreading::Yield();
    }
    ECBase::ECString s(*static_cast<const ECBase::ECString *>(name));
    ECResMan::GpuRimName(&s);
    while (mgr->GetRimLoadState(&s) == 1)
    {
        Multithreading::Yield();
    }
}

// From src/Resources/0x007064F0_SpellRimSlots_WaitForTemplateRim.cpp
// FUNCTION: 0x007064F0
void __cdecl SpellRimSlots::WaitForTemplateRim(void *name)
{
    if (static_cast<ECBase::ECString *>(name)->empty())
    {
        return;
    }
    unsigned int i = 0;
    char *p = "";
    for (; i < 9; ++i)
    {
        if (p[0x1c] != 0 && ((ECBase::ECString *)p)->EqualsNoCase((ECBase::ECString *)name))
        {
            WaitUntilLoaded(&FormPackage::s_slots[i]);
            return;
        }
        p = p + 0x40;
    }
}

// From src/Resources/0x00706EF0_SpellRimSlots_ReleaseById.cpp
// FUNCTION: 0x00706EF0
void __cdecl SpellRimSlots::ReleaseById(unsigned int id)
{
    unsigned int i;
    char *p = ((char *)FormPackage::s_slots) + 0x28;
    for (i = 0; i < 9; ++i)
    {
        if (*(int *)(p - 0x2c) == (int)id && *(int *)(p + 8) == 0 && p[0x10] != 0)
        {
            RimRefCount::Release(&FormPackage::s_slots[i]);
            return;
        }
        p = p + 0x40;
    }
}

// From src/Resources/0x00707000_SpellRimSlots_OnScriptEvent.cpp
// FUNCTION: 0x00707000
void __cdecl SpellRimSlots::OnScriptEvent(void *event)
{
    CScriptEvent *scriptEvent = static_cast<CScriptEvent *>(event);
    if (scriptEvent->type == 0x3f0)
    {
        unsigned int id = scriptEvent->GetInteger(0);
        ReleaseById(id);
    }
}

#include "Animation/KeyedEntryList.h"
#include "ECBase/ECDynArray.h"
#include "WStringMap.h"

#include "Graphics/IBaseObject.h"

extern WStringMap<int> g_rimRefCounts;

static __forceinline const ECBase::ECString &RimKey(const WStringMap<int> &m, const WStringMap<int>::Iterator &i)
{
    return i.valid ? i.it->first : m.name;
}

namespace SpellRimSlots
{

// From src/Resources/0x00706C00_SpellRimSlots_ReleaseAll.cpp
// FUNCTION: 0x00706C00
void __cdecl ReleaseAll()
{
    volatile unsigned int first;
    volatile unsigned int last;
    KeyedEntryList::s_entries.GetFirstAndLast((void *)&first, (void *)&last);
    unsigned int p = first;
    unsigned int end = last;
    if (p < end)
    {
        do
        {
            KeyedEntryList::Entry *e = (KeyedEntryList::Entry *)p;
            if (e->obj != 0)
            {
                delete reinterpret_cast<Graphics::IBaseObject *>(e->obj);
            }
            p += sizeof(KeyedEntryList::Entry);
        } while (p < end);
    }
    reinterpret_cast<ECBase::ECDynArray<KeyedEntryList::Entry> *>(&KeyedEntryList::s_entries)->Clear(false);

    WStringMap<int>::Iterator it;
    g_rimRefCounts.Begin(it);
    while (it.valid)
    {
        if (g_rimRefCounts.Value(it) > 0)
        {
            ECResMan::Manager()->ReleaseRim(const_cast<ECBase::ECString *>(&RimKey(g_rimRefCounts, it)));
        }
        g_rimRefCounts.Next(it);
    }
    g_rimRefCounts.map.clear();
}

} // namespace SpellRimSlots
