#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "CCModule.h"
#include "CSAreaList.h" // verified class header (tools/adopt.py)
#include "ObjectTimer.h" // verified class header (tools/adopt.py)
#include "SmartData/Attribute.h"

class CScriptEvent
{
public:
    virtual void Fire(int flag);
    char pad4[0x20 - 4];
    int id20;
};

class CVirtualMachine
{
public:
    int RunScript(void* script, int a, int b, int c);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCArea
{
public:
    int Update(float dt);
};

class ArmyControl
{
public:
    void UpdateCooldowns(float dt);
};

class Core
{
public:
    template <class T> void VectorRemoveValue(T value);
};

// From src/World/0x00602650_CCModule_SetNamedSlot.cpp

// FUNCTION: 0x00602650
int CCModule::SetNamedSlot(ECBase::ECString* a, int b)
{
    ECBase::ECString s = a->Left(0x40);
    const wchar_t* tag = s.c_str();
    unsigned int index = FindTagIndex(tag);
    TagIndexEntry e;
    e.unk84 = b;
    const wchar_t* p = s.c_str();
    wchar_t* d = e.name;
    wchar_t c;
    do {
        c = *p;
        *d = c;
        ++p;
        ++d;
    } while (c != 0);
    if ((int)index < (int)tagIndex.size()) {
        tagIndex.InsertAt(e, index);
    } else {
        tagIndex.push_back(e);
    }
    return 1;
}

// From src/World/0x005FE800_CCModule_Update.cpp
// FUNCTION: 0x005FE800
int CCModule::Update(float dt)
{
    CCArea* area = CurrentArea();
    if (area != 0) {
        area->Update(dt);
    }
    if (armyControl != 0) {
        armyControl->UpdateCooldowns(dt);
    }
    return 1;
}

// From src/World/0x005FFD50_CCModule_UnregisterEventListener.cpp
// FUNCTION: 0x005FFD50
void CCModule::UnregisterEventListener(void* listener, int eventId)
{
    void* pvVar1 = FindEventListener(eventId);
    if (pvVar1 != 0) {
        eventId = (int)listener;
        ((Core*)((char*)pvVar1 + 4))->VectorRemoveValue<void*>((void*)&eventId);
    }
}

// From src/World/0x005FE140_CCModule_DropAreaList.cpp
// FUNCTION: 0x005FE140
void CCModule::DropAreaList()
{
    if (areaList != 0) {
        delete areaList;
        areaList = 0;
    }
}

// From src/World/0x005FE200_CCModule_UpdateAreaList.cpp
// FUNCTION: 0x005FE200
void CCModule::UpdateAreaList()
{
    if (areaList != 0) {
        if (areaList->UpdateStep() == 0) {
            timer->Update();
            return;
        }
    }
}

// From src/World/0x005FE230_CCModule_LoadAreas.cpp
// FUNCTION: 0x005FE230
int CCModule::LoadAreas()
{
    return areaList->LoadAreas();
}

// From src/World/0x005FE460_CCModule_RestoreStateOnAreas.cpp
// FUNCTION: 0x005FE460
void CCModule::RestoreStateOnAreas()
{
    areaList->RestoreStateOnAreas();
}

// From src/World/0x005FE840_CCModule_RunEventScript.cpp
// FUNCTION: 0x005FE840
void CCModule::RunEventScript(CScriptEvent* ev, void* script, bool fire)
{
    CScriptEvent* prev = currentEvent;
    currentEvent = ev;
    g_pVirtualMachine->RunScript(script,
        ((SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
             SmartData::ObserverNotification>*)((char*)this + 4))
            ->Get(),
        1, ev->id20);
    if (fire) {
        ev->Fire(1);
    }
    currentEvent = prev;
}

// From src/World/0x00600BD0_CCModule_GetAreaRowByTag.cpp
// FUNCTION: 0x00600BD0
Gff4::StructReader CCModule::GetAreaRowByTag(ECBase::ECString tag)
{
    Gff4::StructReader result;
    result.image = 0;
    result.imageSize = 0;
    result.dataPtr = 0;

    if (areaMap.map.find(tag) != areaMap.map.end()) {
        int idx = areaMap.GetOrDefault(tag);
        if (idx != -1) {
            result = areaListReader.GetStructElement((unsigned int)idx);
        }
    } else {
        for (unsigned int i = 0; i < addInAreaMaps.size(); ++i) {
            AreaListEntry& row = addInAreaMaps[i];
            if (row.map.find(tag) != row.map.end()) {
                int idx = addInAreaMaps[i].GetOrDefault(tag);
                Gff4::StructReader found;
                found = unk32C[i].GetStructElement((unsigned int)idx);
                return found;
            }
        }
    }
    return result;
}
