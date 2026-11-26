#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "CCModule.h"

class CCArea {
public:
    int Update(float dt);
};

class ArmyControl {
public:
    void UpdateCooldowns(float dt);
};

class Core {
public:
    template<class T> void VectorRemoveValue(T value);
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
