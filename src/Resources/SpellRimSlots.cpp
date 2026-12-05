#include "PCH/ResourcesPCH.h"
#include "SpellRimSlots.h"
#include "ECResMan/ResMan.h"
#include "ECResMan.h"
#include "CScriptEvent.h"
#include "FormSlot.h"
#include "ECBase/ECString.h"
#include "Animation/KeyedEntryList.h"
#include "ECBase/ECDynArray.h"
#include "WStringMap.h"
#include "Graphics/IBaseObject.h"
#include "CCArea.h"
#include "SharedCharacterStage.h"
#include "CClientExoApp.h"
#include "EC/ChunkManager.h"
#include "IRoomLayout.h"
#include "Math/Vector4f.h"

extern CClientExoApp *g_clientExoApp;

#undef Yield

namespace Multithreading
{
void __cdecl Yield();
}

namespace RimRefCount
{
void __cdecl Release(void *name);
}

// FUNCTION: 0x00706360
void __cdecl SpellRimSlots::Refresh()
{
    unsigned int i = 0;
    do
    {
        FormPackage::s_slots[i].loaded = ECResMan::Manager()->IsRimRegistered(&FormPackage::s_slots[i].rimName);
        ++i;
    } while (i < 9);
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
    for (unsigned int i = 0; i < 9; ++i)
    {
        if (FormPackage::s_slots[i].loaded &&
            FormPackage::s_slots[i].templateName.EqualsNoCase(*static_cast<ECBase::ECString *>(name)))
        {
            WaitUntilLoaded(&FormPackage::s_slots[i].rimName);
            return;
        }
    }
}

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
            ECResMan::Manager()->ReleaseRim(*(const_cast<ECBase::ECString *>(&RimKey(g_rimRefCounts, it))));
        }
        g_rimRefCounts.Next(it);
    }
    g_rimRefCounts.map.clear();
}

} // namespace SpellRimSlots

// From src/Resources/0x00706EF0_SpellRimSlots_ReleaseById.cpp
// FUNCTION: 0x00706EF0
void __cdecl SpellRimSlots::ReleaseById(unsigned int id)
{
    for (unsigned int i = 0; i < 9; ++i)
    {
        if (FormPackage::s_slots[i].abilityId == (int)id && FormPackage::s_slots[i].templateName.size() == 0 &&
            FormPackage::s_slots[i].loaded)
        {
            RimRefCount::Release(&FormPackage::s_slots[i].rimName);
            return;
        }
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

// NOTE: 0x00707020 and 0x00707040 are actually SharedCharacterStage methods
// (accessing SharedCharacterStage::previousActiveArea at +0x6E8, past
// sizeof(CCArea) == 0x6E8); kept on CCArea to match DAOAddressLibrary.
// FUNCTION: 0x00707020
void CCArea::RestorePreviousActive()
{
    sceneActive = 0;
    CCArea *prev = static_cast<SharedCharacterStage *>(this)->previousActiveArea;
    if (prev != 0)
    {
        prev->SetSceneActive(true);
    }
}

// FUNCTION: 0x00707040
void CCArea::ActivateSavingPrevious()
{
    static_cast<SharedCharacterStage *>(this)->previousActiveArea = g_clientExoApp->GetControlledCreatureArea();
    SetSceneActive(true);
    Math::Vector4f p;
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 0.0f;
    sceneActive = 1;
    void *object = (void *)RoomAt(&p);
    SetFocusObject(object);
    EC::ChunkManager *cm = chunkManager_658;
    if (cm != 0)
    {
        int index = 0;
        unsigned int count = cm->GetRoomCount();
        if ((int)count > 0)
        {
            do
            {
                IRoomLayout *room = cm->GetRoomAtIndex(index);
                if (room != 0)
                {
                    room->SetSeen(1, 0);
                }
                index = index + 1;
                count = cm->GetRoomCount();
            } while (index < (int)count);
        }
    }
}
