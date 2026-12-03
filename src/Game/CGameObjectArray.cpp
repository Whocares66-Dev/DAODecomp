#include "CGameObject.h"
#include "EC/GameObjectProxy.h"
#include "CGameObjectArray.h"
#include "WorldDatabase.h"

// From src/Game/0x00A580E0_CGameObjectArray_AddObject.cpp
// FUNCTION: 0x00A580E0
unsigned int CGameObjectArray::AddObject(unsigned int id, GameObject *obj)
{
    if (obj == 0)
    {
        return 0xffffffff;
    }
    unsigned int r = WorldDatabase::Get()->AddObject(id, obj);
    reinterpret_cast<CGameObject *>(obj)->SetId(r);
    return r;
}

// FUNCTION: 0x00A58120
bool CGameObjectArray::RemoveObject(unsigned int id, unsigned int *out)
{
    *out = 0;
    CGameObject *obj = static_cast<CGameObject *>(WorldDatabase::Get()->FindObject(id, true));
    if (obj != 0)
    {
        SmartData::Attribute<int> *attr = reinterpret_cast<SmartData::Attribute<int> *>(obj->AsModule());
        if (attr != 0)
        {
            *out = attr->Get();
            reinterpret_cast<EC::GameObjectProxy *>(attr)->SetObject(0);
        }
        WorldDatabase::Get()->ReleaseObjectPtr(reinterpret_cast<unsigned int *>(&obj));
    }
    WorldDatabase::Get()->ReleaseObjectById(id);
    return false;
}

// FUNCTION: 0x00A58190
bool CGameObjectArray::GetGameObject(unsigned int id, int *out)
{
    *out = 0;
    CGameObject *obj = static_cast<CGameObject *>(WorldDatabase::Get()->FindObject(id, true));
    if (obj != 0)
    {
        SmartData::Attribute<int> *attr = reinterpret_cast<SmartData::Attribute<int> *>(obj->AsModule());
        if (attr != 0)
        {
            *out = attr->Get();
        }
        WorldDatabase::Get()->ReleaseObjectPtr(reinterpret_cast<unsigned int *>(&obj));
    }
    bool ok = (*out == 0);
    return ok;
}

// From src/Game/0x00A58210_CGameObjectArray_RemoveObject.cpp
// FUNCTION: 0x00A58210
bool CGameObjectArray::RemoveObject(unsigned int id)
{
    return RemoveObject(id, &id);
}
