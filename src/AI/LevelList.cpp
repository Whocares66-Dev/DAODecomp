#include "../../include/AIMaster/LevelList.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();

class CClientExoApp {
public:
    CGameObject* GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

template<> std::vector<unsigned int>::vector(size_type);

// From src/AI/0x0064AC10_AIMaster_LevelList_NextObject.cpp
// FUNCTION: 0x0064AC10 AIMaster::LevelList::NextObject
CCObject* AIMaster::LevelList::NextObject()
{
    int count = objectIds.size();
    if (count != 0) {
        ++cursor;
        if (cursor >= static_cast<int>(objectIds.size())) {
            cursor = 0;
        }
        unsigned int id = objectIds[cursor];
        CClientExoApp* app = g_clientExoApp;
        CGameObject* obj = app->GetGameObjectById(id);
        if (obj && obj->vf18()) {
            return reinterpret_cast<CCObject*>(obj->vf18());
        }
    }
    return 0;
}

// From src/AI/0x0064B210_AIMaster_LevelList_Remove.cpp
// FUNCTION: 0x0064B210
int AIMaster::LevelList::Remove(unsigned int objectId)
{
    if (Core::VectorContains(&objectId) == true) {
        VectorRemoveValue<void*>(&objectId);
    }
    return 1;
}

// From src/AI/0x0064B290_AIMaster_LevelList_LevelList.cpp
// FUNCTION: 0x0064B290
AIMaster::LevelList::LevelList() : objectIds(0), cursor(0) {}

// From src/AI/0x0064B2B0_AIMaster_LevelList_AddUnique.cpp
// FUNCTION: 0x0064B2B0
int AIMaster::LevelList::AddUnique(unsigned int objectId)
{
    if (Core::VectorIndexOf<unsigned int>(&objectId) == -1) {
        VectorPushBack<void*>(&objectId);
    }
    return 1;
}

