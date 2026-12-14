// The original translation unit of the object 0x004D5530..0x004D68D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
#include "WorldDatabase.h"
#include "CClientExoApp.h"
#include "EC/GameObjectProxy.h"
#include "ECResMan/ResourceSource.h"
#include "Resources.h"
#include "Gff4/FieldTypeCode.h"
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"

template __forceinline void std::vector<unsigned int>::push_back(const unsigned int &value);

// From src/Resources/0x004D5530_Resources_State.cpp
// FUNCTION: 0x004D5530
int Resources::State()
{
    int result = 0;
    if (resource != 0)
        result = resource->UpdateLoadState();
    return result;
}

// From src/Resources/0x004D5540_Resources_LockSource.cpp
// FUNCTION: 0x004D5540
int Resources::LockSource() const
{
    if (resource != 0)
    {
        ECResMan::ResourceSource *s = resource->source;
        if (s != 0)
        {
            if (s->Lock(false))
                return true;
        }
    }
    return false;
}

// From src/Resources/0x004D5570_Resources_UnlockSource.cpp
// FUNCTION: 0x004D5570
int Resources::UnlockSource() const
{
    if (resource != 0)
    {
        if (resource->source != 0)
        {
            if (resource->source->Unlock())
                return 1;
        }
    }
    return 0;
}

// From src/Resources/0x004D55A0_Resources_GetSourceName.cpp
// FUNCTION: 0x004D55A0
ECBase::ECString Resources::GetSourceName()
{
    ECBase::ECString result;
    if (resource != 0 && resource->source != 0)
        result = resource->source->name;
    return result;
}

// From src/Resources/0x004D5630_Resources_SourceIsRim.cpp
// FUNCTION: 0x004D5630
bool Resources::SourceIsRim()
{
    if (resource != 0)
    {
        ECResMan::ResourceSource *w = resource->source;
        if (w != 0)
        {
            bool r = w->name.EndsWithNoCase(L".rim", 4);
            return r;
        }
    }
    return false;
}

// From src/Resources/0x004D56D0_Resources_Data.cpp
// FUNCTION: 0x004D56D0
void *Resources::Data() const
{
    void *result = 0;
    if ((unsigned char)LockSource())
    {
        result = resource->GetBuffer();
        UnlockSource();
        if (result != 0)
            return result;
    }
    ECBase::ECString name;
    int state = resource->UpdateLoadState();
    switch (state)
    {
    case 0:
        name.Assign(L"Not Loaded");
        break;
    case 1:
        name.Assign(L"Loading");
        break;
    case 2:
        name.Assign(L"Loaded");
        break;
    case 3:
        name.Assign(L"Error On Load");
        break;
    }
    return result;
}

// From src/Resources/0x004D57B0_Resources_Size.cpp
// FUNCTION: 0x004D57B0
int Resources::Size() const
{
    int result = 0;
    if ((unsigned char)LockSource())
    {
        result = resource->length;
        UnlockSource();
    }
    return result;
}

// From src/Resources/0x004D57D0_Resources_GetName.cpp
// FUNCTION: 0x004D57D0
ECBase::ECString Resources::GetName()
{
    ECBase::ECString result;
    if ((unsigned char)LockSource())
    {
        result = resource->name;
        UnlockSource();
    }
    return result;
}

// From src/Resources/0x004D5860_Resources_Release.cpp
// FUNCTION: 0x004D5860
void Resources::Release()
{
    if (resource != 0)
    {
        if ((unsigned char)LockSource())
        {
            Resource *r = resource;
            ECResMan::Manager()->ReleaseResource(r);
            UnlockSource();
            resource = 0;
        }
    }
}

// FUNCTION: 0x004D5890
Resources::~Resources()
{
    Release();
}

// From src/Resources/0x004D58A0_Resources_Assign.cpp
// FUNCTION: 0x004D58A0
void Resources::Assign(const Resources *other)
{
    if (other->resource != resource)
    {
        if (resource != 0)
            Release();
        resource = other->resource;
        if ((unsigned char)LockSource())
        {
            resource->AddReference();
            UnlockSource();
        }
    }
}

// From src/Resources/0x004D58E0_Resources_Resources_copy.cpp
// FUNCTION: 0x004D58E0
Resources::Resources(const Resources &other)
{
    resource = 0;
    Assign(&other);
}

// From src/Resources/0x004D5900_Resources_operator.cpp
// FUNCTION: 0x004D5900
Resources &Resources::operator=(const Resources &other)
{
    Assign(&other);
    return *this;
}

// From src/World/0x004D5920_WorldDatabase_IdPool_IdPool.cpp
// FUNCTION: 0x004D5920
WorldDatabase::IdPool::IdPool(unsigned int first, unsigned int last) throw()
{
    if (first == 0)
    {
        first = 1;
    }
    this->first = first;
    this->last = last;
    this->lastGiven = first - 1;
    wrapped = false;
}

// FUNCTION: 0x004D5950
bool WorldDatabase::AddObjectRef(EC::WDObject *object, int unused)
{
    object->IncrementRefCount();
    return true;
}

// From src/Resources/0x004D5960_Resources_WaitLoaded.cpp
// FUNCTION: 0x004D5960
bool Resources::WaitLoaded(Resources *self)
{
    int s = self->State();
    if (s == 1)
    {
        do
        {
            Multithreading::Yield();
            s = self->State();
        } while (s == 1);
    }
    if (s == 2)
        return true;
    self->Release();
    return false;
}

// From src/World/0x004D59A0_WorldDatabase_CreateIdPools.cpp
// FUNCTION: 0x004D59A0
void WorldDatabase::CreateIdPools()
{
    idPools[0] = new IdPool(1, 0x3fffffff);
    idPools[1] = new IdPool(0x40000000, 0x7fffffff);
    idPools[2] = new IdPool(0x80000000, 0xfffffffe);
}

// From src/World/0x004D5A20_WorldDatabase_IdPool_Save.cpp
// FUNCTION: 0x004D5A20
void WorldDatabase::IdPool::Save(Gff4::BlockRef *writer, unsigned int group)
{
    writer->SetUInt32(Gff4::FieldId::SavegameWorldDBIDgroup, group);
    writer->SetUInt32(Gff4::FieldId::SavegameWorldDBLastID, this->lastGiven);
}

// From src/Resources/0x004D5A50_Resources_FindNoWait.cpp
// FUNCTION: 0x004D5A50
Resources Resources::FindNoWait(const ECBase::ECString &name, unsigned int mode)
{
    Resource *value = 0;
    if (name.size() != 0)
    {
        value = ECResMan::Manager()->FindResource(name, mode, 0, false);
    }
    return Resources(value);
}

// From src/Resources/0x004D5A90_Resources_FindFast.cpp
// FUNCTION: 0x004D5A90
Resources Resources::FindFast(const ECBase::ECString &name)
{
    Resource *result = 0;
    if (name.size() != 0)
    {
        int type = DAT_00AF0464;
        result = ECResMan::Manager()->FindResource(name, type, 0, true);
    }
    return Resources(result);
}

// From src/World/0x004D5AD0_WorldDatabase_WriteToSave.cpp
// FUNCTION: 0x004D5AD0
void WorldDatabase::WriteToSave(Gff4::BlockRef *saveRef)
{
    Gff4::BlockRef list;
    Gff4::BlockRef element;
    Gff4::BlockRef temp;
    if (saveRef->block != 0)
    {
        saveRef->GetStructListField(&list, Gff4::FieldId::SavegameWorldDatabase);
        if (list.block != 0)
        {
            list.ResizeList(3);
            list.GetStructListElement(&element, 0);
            idPools[1]->Save(&element, 1);
            element = *list.GetStructListElement(&temp, 1);
            idPools[0]->Save(&element, 0);
            element = *list.GetStructListElement(&temp, 2);
            idPools[2]->Save(&element, 2);
        }
    }
}

// From src/Resources/0x004D5BA0_Resources_Find.cpp
// FUNCTION: 0x004D5BA0
Resources Resources::Find(const ECBase::ECString &name, unsigned int mode)
{
    bool graphics = Multithreading::GetCurrentThreadId() == g_graphicsThreadId;
    if (graphics && g_clientExoApp)
    {
        if (g_clientExoApp->GetGameMode() == ScriptConst::GM_EXPLORE ||
            g_clientExoApp->GetGameMode() == ScriptConst::GM_COMBAT)
            return FindFast(name);
    }
    Resources local = FindNoWait(name, mode);
    if (local.resource != 0)
        WaitLoaded(&local);
    return local;
}

// From src/World/0x004D5CD0_WorldDatabase_IdPool_Load.cpp
// FUNCTION: 0x004D5CD0
void WorldDatabase::IdPool::Load(Gff4::BlockRef *saveStruct)
{
    unsigned int v = saveStruct->GetRawDword(Gff4::FieldId::SavegameWorldDBLastID, this->lastGiven);
    if (v < this->last && v >= this->first)
    {
        this->lastGiven = v;
    }
}

// From src/World/0x004D5D00_WorldDatabase_ReadFromSave.cpp
// FUNCTION: 0x004D5D00
void WorldDatabase::ReadFromSave(Gff4::BlockRef *saveRef)
{
    if (saveRef->block != 0)
    {
        Gff4::BlockRef list;
        saveRef->GetStructListField(&list, Gff4::FieldId::SavegameWorldDatabase);
        if (list.block != 0)
        {
            unsigned int count = list.GetListCount();
            unsigned int index = 0;
            if (count > 0)
            {
                unsigned int tmp = 0xffffffff;
                do
                {
                    Gff4::BlockRef buf;
                    Gff4::BlockRef element = *list.GetStructListElement(&buf, index);
                    unsigned int type = element.GetRawDword(Gff4::FieldId::SavegameWorldDBIDgroup, tmp);
                    if (type == 1)
                    {
                        idPools[1]->Load(&element);
                    }
                    else if (type == 0)
                    {
                        idPools[0]->Load(&element);
                    }
                    else if (type == 2)
                    {
                        idPools[2]->Load(&element);
                    }
                    ++index;
                } while (index < count);
            }
        }
    }
}

// From src/World/0x004D5DC0_WorldDatabase_TakeNextId.cpp
// FUNCTION: 0x004D5DC0
unsigned int WorldDatabase::TakeNextId(int poolIndex)
{
    unsigned int result = 0xffffffff;
    IdPool *pool = idPools[poolIndex];
    if (pool != 0)
    {
        ++pool->lastGiven;
        if (pool->lastGiven >= pool->last)
        {
            pool->wrapped = true;
            pool->lastGiven = pool->first - 1;
        }
        if (!pool->wrapped)
        {
            result = pool->lastGiven;
        }
        else
        {
            unsigned int start = pool->lastGiven;
            unsigned int key = start;
            while (*Find(key) != 0)
            {
                ++key;
                if (key >= 0xffffffff)
                {
                    key = pool->first - 1;
                }
                if (key == start)
                {
                    return 0xffffffff;
                }
                pool->lastGiven = key;
            }
            return key;
        }
    }
    return result;
}

// From src/World/0x004D5E60_WorldDatabase_TakeId.cpp
// FUNCTION: 0x004D5E60
bool WorldDatabase::TakeId(unsigned int id, int group)
{
    bool result = false;
    IdPool *pool = idPools[group];
    if (pool != 0)
    {
        if (id > pool->lastGiven && !pool->wrapped)
        {
            pool->lastGiven = id;
            result = true;
        }
        else if (*Find(id) == 0)
        {
            if (id > pool->lastGiven)
            {
                pool->lastGiven = id;
            }
            result = true;
        }
    }
    return result;
}

// FUNCTION: 0x004D5EB0
EC::WDObject *WorldDatabase::FindObject(unsigned int id, bool take)
{
    if (id == 0xffffffff)
    {
        return 0;
    }
    EC::WDObject *object = *Find(id);
    if (object != 0)
    {
        bool ok;
        if (take)
        {
            ok = AddObjectRef(object, 0);
        }
        else
        {
            ok = AddObjectRefAlt(object, 0);
        }
        if (!ok)
        {
            object = 0;
        }
    }
    return object;
}

// Identical body folded by /OPT:ICF into WorldDatabase::AddObjectRef (0x004D5950);
// placed after FindObject so VC8 does not merge the two arms of FindObject.
bool WorldDatabase::AddObjectRefAlt(EC::WDObject *object, int unused)
{
    object->IncrementRefCount();
    return true;
}

// FUNCTION: 0x004D5F00
bool WorldDatabase::GetObjectIds(std::vector<unsigned int> &outIds)
{
    for (Cursor cursor = First(); cursor.second; Next(cursor))
    {
        EC::WDObject *object = GetValue(cursor);
        if (object)
        {
            outIds.push_back(object->GetId());
        }
    }
    return true;
}

// FUNCTION: 0x004D5FD0 stdext::_Hash<stdext::_Hmap_traits<unsigned int,EC::WDObject*> >::insert

// FUNCTION: 0x004D6450 stdext::_Hash<stdext::_Hmap_traits<unsigned int,EC::WDObject*> >::clear

// From src/World/0x004D64C0_WorldDatabase_IdPool_DefineSaveStruct.cpp
// FUNCTION: 0x004D64C0
int WorldDatabase::IdPool::DefineSaveStruct(Gff4::RootedFile *r)
{
    Gff4::Template local(0x45424457);
    AddField(local, Gff4::FieldId::SavegameWorldDBIDgroup, Gff4::kFieldTypeUint32);
    AddField(local, Gff4::FieldId::SavegameWorldDBLastID, Gff4::kFieldTypeUint32);
    return r->AddTemplate(&local);
}

// From src/World/0x004D6570_WorldDatabase_DefineSaveStruct.cpp
// FUNCTION: 0x004D6570
void WorldDatabase::DefineSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry)
{
    unsigned int v = IdPool::DefineSaveStruct(registry);
    templ->AddField(Gff4::FieldId::SavegameWorldDatabase, Gff4::FieldType(v | 0xc0000000));
}

// From src/World/0x004D65A0_WorldDatabase_WorldDatabase.cpp
// FUNCTION: 0x004D65A0
WorldDatabase::WorldDatabase()
{
    CreateIdPools();
}

// From src/World/0x004D6610_WorldDatabase_AddObjectWithId.cpp
// FUNCTION: 0x004D6610
unsigned int WorldDatabase::AddObjectWithId(EC::WDObject *proxy, unsigned int askedId)
{
    unsigned int result = 0xffffffff;
    if (proxy != 0)
    {
        int poolIndex = 0;
        unsigned int id;
        if (askedId != 0xffffffff)
        {
            id = askedId;
            poolIndex = 1;
            if (askedId < idPools[0]->first || askedId > idPools[0]->last)
            {
                if (askedId >= idPools[2]->first && askedId <= idPools[2]->last)
                {
                    poolIndex = 2;
                }
            }
            else
            {
                poolIndex = 0;
            }
            if (!TakeId(askedId, poolIndex))
            {
                id = TakeNextId(poolIndex);
            }
        }
        else
        {
            id = TakeNextId(0);
        }
        proxy->SetId(id);
        insert(std::make_pair(id, proxy));
        result = id;
    }
    return result;
}

// FUNCTION: 0x004D66A0
void WorldDatabase::DeleteAllObjects()
{
    for (const_iterator it = begin(); it != end(); ++it)
    {
        delete (*it).second;
    }
    clear();
}

// From src/World/0x004D6700_WorldDatabase_Reset.cpp
// FUNCTION: 0x004D6700
void WorldDatabase::Reset(bool recreatePools)
{
    DeleteAllObjects();
    if (idPools[0] != 0)
    {
        delete idPools[0];
        idPools[0] = 0;
    }
    if (idPools[1] != 0)
    {
        delete idPools[1];
        idPools[1] = 0;
    }
    if (idPools[2] != 0)
    {
        delete idPools[2];
        idPools[2] = 0;
    }
    if (recreatePools)
    {
        CreateIdPools();
    }
}

// From src/World/0x004D6760_WorldDatabase_AddObject.cpp
// FUNCTION: 0x004D6760
unsigned int WorldDatabase::AddObject(unsigned int id, CGameObject *obj)
{
    EC::GameObjectProxy *proxy = new EC::GameObjectProxy(id);
    proxy->SetObject(obj);
    return AddObjectWithId(proxy, id);
}

// FUNCTION: 0x004D67E0
void WorldDatabase::ReleaseObjectById(unsigned int id)
{
    if (id != 0xffffffff)
    {
        EC::WDObject *object = *Find(id);
        if (object != 0)
        {
            if (object->GetRefCount() > 1)
            {
                object->DecrementRefCount();
                return;
            }
            erase(id);
            delete object;
        }
    }
}

// From src/World/0x004D6840_WorldDatabase_ReleaseObjectRef.cpp
// FUNCTION: 0x004D6840
void WorldDatabase::ReleaseObjectRef(EC::WDObject **slot)
{
    if (*slot != 0)
    {
        unsigned int count = (*slot)->GetRefCount();
        if (count > 1)
        {
            (*slot)->DecrementRefCount();
            return;
        }
        unsigned int id = (*slot)->GetId();
        this->erase(id);
        if (*slot != 0)
        {
            delete *slot;
        }
        *slot = 0;
    }
}

// FUNCTION: 0x004D68A0
void WorldDatabase::ReleaseObject(EC::WDObject *object, int unused)
{
    ReleaseObjectRef(&object);
}

// From src/World/0x004D68B0_WorldDatabase_ReleaseObjectPtr.cpp
// FUNCTION: 0x004D68B0
void WorldDatabase::ReleaseObjectPtr(EC::WDObject **slot)
{
    if (*slot != 0)
    {
        ReleaseObject(*slot, 0);
    }
    *slot = 0;
}

void WorldDatabase::InitHooks()
{
}
