// The object 0x00706360..0x007070F0: the spell-form rim slots, the rim reference counts and KeyedEntryList, whose
// functions interleave in the exe. One .CRT$XCU block holds the initializers of g_rimRefCounts (0x00AD18A0),
// KeyedEntryList::s_entries (0x00AD18C0) and FormPackage::s_slots (0x00AD18E0), defined in that order at the end;
// FormPackage's functions sit among the slot functions.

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
#include "RimRefCount.h"
#include "CCObject.h"
#include "FormPackage.h"
#include <algorithm>

template __declspec(noinline) int &std::map<ECBase::ECString, int>::operator[](const ECBase::ECString &);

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

// FUNCTION: 0x007064B0
void __cdecl FormPackage::WaitLoadedForAbility(int ability)
{
    for (unsigned i = 0; i < 9; ++i)
    {
        if (s_slots[i].abilityId == ability && s_slots[i].loaded)
        {
            SpellRimSlots::WaitUntilLoaded(&s_slots[i].rimName);
            return;
        }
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

// FUNCTION: 0x007065D0
void KeyedEntryList::GetFirstAndLast(void *outFirst, void *outLast)
{
    if (!entries.empty())
    {
        *(Entry **)outFirst = &entries.front();
        *(Entry **)outLast = &entries.back() + 1;
        return;
    }
    *(Entry **)outFirst = 0;
    *(Entry **)outLast = 0;
}

// FUNCTION: 0x00706700
bool KeyedEntryList::ReleaseIfListed(void *object)
{
    Entry *first;
    Entry *last;
    s_entries.GetFirstAndLast(&first, &last);
    Entry *entry = first;
    Entry *end = last;
    if (entry >= end)
    {
        return false;
    }
    do
    {
        if (entry->obj == object)
        {
            reinterpret_cast<Graphics::IBaseObject *>(entry->obj)->ClearFlagBits(1);
            return true;
        }
        ++entry;
    } while (entry < end);
    return false;
}

// FUNCTION: 0x00706750
void KeyedEntryList::RemoveValue(void *value)
{
    entries.erase(std::remove(entries.begin(), entries.end(), *(Entry *)value), entries.end());
}

// FUNCTION: 0x007067C0
void *KeyedEntryList::TakeByKey(unsigned key, unsigned *extra)
{
    Entry *first;
    Entry *last;
    s_entries.GetFirstAndLast(&first, &last);
    for (Entry *entry = first; entry < last; ++entry)
    {
        if (entry->key == key)
        {
            *extra = entry->value;
            Graphics::IBaseObject *model = reinterpret_cast<Graphics::IBaseObject *>(entry->obj);
            s_entries.RemoveValue(entry);
            if (model != 0)
            {
                model->SetFlagBits(1);
            }
            return model;
        }
    }
    return 0;
}

WStringMap<int> g_rimRefCounts(0);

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

// From src/Animation/0x00706DE0_KeyedEntryList_Replace.cpp
// FUNCTION: 0x00706DE0
void KeyedEntryList::Replace(unsigned key, void *object, unsigned extra)
{
    void *first;
    void *last;
    unsigned original = (unsigned)object;
    if (original != 0)
    {
        Entry entry;
        entry.key = key;
        entry.value = extra;
        entry.obj = static_cast<AnimModel *>(object);
        s_entries.GetFirstAndLast(&first, &last);
        Entry *value = (Entry *)first;
        Entry *end = (Entry *)last;
        while (value < end)
        {
            if (value->key == key)
            {
                AnimModel *old = value->obj;
                if ((unsigned)old != original && old != 0)
                {
                    delete reinterpret_cast<Graphics::IBaseObject *>(old);
                }
                s_entries.RemoveValue(value);
                break;
            }
            ++value;
        }
        s_entries.entries.push_back(entry);
    }
}

// FUNCTION: 0x00706E70
void FormPackage::AcquireForAbility(int ability)
{
    for (unsigned i = 0; i < 9; ++i)
    {
        if (s_slots[i].abilityId == ability && s_slots[i].loaded)
        {
            RimRefCount::Acquire(&s_slots[i].rimName);
            return;
        }
    }
}

// FUNCTION: 0x00706EB0
void __cdecl FormPackage::ReleaseForAbility(int ability)
{
    for (unsigned i = 0; i < 9; ++i)
    {
        if (s_slots[i].abilityId == ability && s_slots[i].loaded)
        {
            RimRefCount::Release(&s_slots[i].rimName);
            return;
        }
    }
}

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

// FUNCTION: 0x00706F30
void __cdecl FormPackage::ReleaseForCreatureTemplate(void *creature)
{
    ECBase::ECString local(static_cast<CCObject *>(creature)->wsA);
    if (local.size() != 0)
    {
        unsigned i = 0;
        do
        {
            if (s_slots[i].loaded && s_slots[i].templateName.EqualsNoCase(local))
            {
                RimRefCount::Release(&s_slots[i].rimName);
                break;
            }
            ++i;
        } while (i < 9);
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

// FUNCTION: 0x00AD18C0 `dynamic initializer for 'KeyedEntryList::s_entries''
// FUNCTION: 0x00AD7430 `dynamic atexit destructor for 'KeyedEntryList::s_entries''
KeyedEntryList KeyedEntryList::s_entries;

FormSlot FormPackage::s_slots[9] = {
    {0x186F0, L"GolemForm.rim", L"", false},
    {0x186F1, L"MouseForm.rim", L"", false},
    {0x186F3, L"BurningForm.rim", L"", false},
    {0x186F4, L"SpiritForm.rim", L"", false},
    {0x4270, L"SpiderForm.rim", L"", false},
    {0x4272, L"BearForm.rim", L"", false},
    {0x5B, L"SummonBear.rim", L"bear_black.utc", false},
    {0x5D, L"SummonSpider.rim", L"spider_poisonous.utc", false},
    {0x3EC, L"SummonWolf.rim", L"wolf.utc", false},
};
