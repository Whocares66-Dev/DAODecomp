#include "WorldDatabase.h"
#include "EC/GameObjectProxy.h"
#include "Stub.h"

extern WorldDatabase *g_worldDatabase;
void FUN_005BDCF0(); // Folded no-op.

typedef stdext::_Hmap_traits<unsigned int, EC::WDObject *, ECBase::ECHashParams<unsigned int>,
                             std::allocator<std::pair<const unsigned int, EC::WDObject *> >, false>
    WorldObjectHashTraits;
typedef stdext::_Hash<WorldObjectHashTraits> WorldObjectHash;

// Keep the executable's out-of-line STL calls and inline the vector append.
template <> void WorldObjectHash::clear();
template <> WorldObjectHash::size_type WorldObjectHash::erase(const key_type &key);
template <> std::pair<WorldObjectHash::iterator, bool> WorldObjectHash::insert(const value_type &value);
template <>
std::vector<unsigned int>::iterator std::vector<unsigned int>::insert(iterator where, const unsigned int &value);
template __forceinline void std::vector<unsigned int>::push_back(const unsigned int &value);

class IdProxy
{
  public:
    virtual void unk0();
    virtual void unk4(unsigned int id);
};

// FUNCTION: 0x004C52E0
WorldDatabase *WorldDatabase::CreateInstance()
{
    FUN_005BDCF0();
    return g_worldDatabase = new WorldDatabase();
}

// From src/World/0x004C5360_WorldDatabase_DestroyInstance.cpp
// FUNCTION: 0x004C5360
void WorldDatabase::DestroyInstance()
{
    if (g_worldDatabase != 0)
    {
        g_worldDatabase->Reset(false);
        g_worldDatabase = 0;
    }
}

// From src/World/0x004C5380_WorldDatabase_Get.cpp
// FUNCTION: 0x004C5380
WorldDatabase *WorldDatabase::Get()
{
    return g_worldDatabase;
}

// FUNCTION: 0x004D5950
bool WorldDatabase::AddObjectRef(EC::WDObject *object, int unused)
{
    object->vf08();
    return true;
}

// From src/World/0x004D59A0_WorldDatabase_CreateIdPools.cpp
// FUNCTION: 0x004D59A0
void WorldDatabase::CreateIdPools()
{
    this->idPoolGroup0 = new IdPool(1, 0x3fffffff);
    this->idPoolGroup1 = new IdPool(0x40000000, 0x7fffffff);
    this->idPoolGroup2 = new IdPool(0x80000000, 0xfffffffe);
}

// From src/World/0x004D5AD0_WorldDatabase_WriteToSave.cpp
// FUNCTION: 0x004D5AD0
void WorldDatabase::WriteToSave(Gff4::BlockRef *saveRef)
{
    Gff4::BlockRef list;
    unsigned int local_24[3];
    unsigned int local_c[3];
    if (saveRef->block != 0)
    {
        saveRef->GetStructListField(&list, 0x4074);
        if (list.block != 0)
        {
            list.ResizeList(3);
            list.GetStructListElement(local_24, 0);
            idPoolGroup1->Save((Gff4::BlockRef *)local_24, 1);
            unsigned int *p = (unsigned int *)list.GetStructListElement(local_c, 1);
            local_24[0] = p[0];
            local_24[1] = p[1];
            local_24[2] = p[2];
            idPoolGroup0->Save((Gff4::BlockRef *)local_24, 0);
            p = (unsigned int *)list.GetStructListElement(local_c, 2);
            local_24[0] = p[0];
            local_24[1] = p[1];
            local_24[2] = p[2];
            idPoolGroup2->Save((Gff4::BlockRef *)local_24, 2);
        }
    }
}

// From src/World/0x004D5D00_WorldDatabase_ReadFromSave.cpp
// FUNCTION: 0x004D5D00
void WorldDatabase::ReadFromSave(Gff4::BlockRef *saveRef)
{
    if (saveRef->block != 0)
    {
        Gff4::BlockRef list;
        saveRef->GetStructListField(&list, 0x4074);
        if (list.block != 0)
        {
            unsigned int count = list.GetListCount();
            unsigned int index = 0;
            if (count > 0)
            {
                unsigned int tmp = 0xffffffff;
                do
                {
                    unsigned int buf[3];
                    Gff4::BlockRef *__restrict p = (Gff4::BlockRef *)list.GetStructListElement(buf, index);
                    Gff4::BlockRef e = *p;
                    unsigned int type = e.GetRawDword(0x4075, &tmp);
                    if (type == 1)
                    {
                        idPoolGroup1->Load(&e);
                    }
                    else if (type == 0)
                    {
                        idPoolGroup0->Load(&e);
                    }
                    else if (type == 2)
                    {
                        idPoolGroup2->Load(&e);
                    }
                    index = index + 1;
                } while (index < count);
            }
        }
    }
}

// From src/World/0x004D5DC0_WorldDatabase_TakeNextId.cpp
// FUNCTION: 0x004D5DC0
int WorldDatabase::TakeNextId(int poolIndex)
{
    int result = -1;
    IdPool *pool = (&idPoolGroup0)[poolIndex];
    if (pool != 0)
    {
        pool->lastGiven = pool->lastGiven + 1;
        if (pool->lastGiven >= pool->last)
        {
            pool->wrapped = 1;
            pool->lastGiven = pool->first - 1;
        }
        if (pool->wrapped == 0)
        {
            result = pool->lastGiven;
        }
        else
        {
            unsigned int start = pool->lastGiven;
            unsigned int key = start;
            while (*Find(key) != 0)
            {
                key = key + 1;
                if (key >= 0xffffffff)
                {
                    key = pool->first - 1;
                }
                if (key == start)
                {
                    return -1;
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
    IdPool *pool = (&idPoolGroup0)[group];
    if (pool != 0)
    {
        if (id > pool->lastGiven && pool->wrapped == result)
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
void *WorldDatabase::FindObject(unsigned int id, bool take)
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

// FUNCTION: 0x004D5F00
bool WorldDatabase::GetObjectIds(std::vector<unsigned int> &outIds)
{
    if (!empty())
    {
        Cursor cursor = First();
        do
        {
            EC::WDObject *object = GetValue(cursor);
            if (object != 0)
            {
                outIds.push_back(object->vf18());
            }
            Next(cursor);
        } while (cursor.second);
    }
    return true;
}

// From src/World/0x004D6570_WorldDatabase_DefineSaveStruct.cpp
// FUNCTION: 0x004D6570
void WorldDatabase::DefineSaveStruct(Gff4::Template *templ, Gff4::RootedFile *registry)
{
    unsigned int v = IdPool::DefineSaveStruct(registry);
    templ->AddField(0x4074, Gff4::FieldType(v | 0xc0000000));
}

// From src/World/0x004D65A0_WorldDatabase_WorldDatabase.cpp
// FUNCTION: 0x004D65A0
WorldDatabase::WorldDatabase()
{
    CreateIdPools();
}

// From src/World/0x004D6610_WorldDatabase_AddObjectWithId.cpp
// FUNCTION: 0x004D6610
int WorldDatabase::AddObjectWithId(void *proxy, int askedId)
{
    int result = -1;
    if (proxy != 0)
    {
        int poolIndex = 0;
        int id;
        if (askedId != -1)
        {
            id = askedId;
            poolIndex = 1;
            if ((unsigned int)askedId < idPoolGroup0->first || (unsigned int)askedId > idPoolGroup0->last)
            {
                if ((unsigned int)askedId >= idPoolGroup2->first && (unsigned int)askedId <= idPoolGroup2->last)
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
        ((IdProxy *)proxy)->unk4(id);
        insert(std::make_pair((unsigned int)id, (EC::WDObject *)proxy));
        result = id;
    }
    return result;
}

// FUNCTION: 0x004D66A0
void WorldDatabase::DeleteAllObjects()
{
    const_iterator it;
    it = begin();
    for (;;)
    {
        const_iterator last = end();
        if (it == last)
        {
            break;
        }
        delete (*it).second;
        ++it;
    }
    clear();
}

// From src/World/0x004D6700_WorldDatabase_Reset.cpp
// FUNCTION: 0x004D6700
void WorldDatabase::Reset(bool recreatePools)
{
    DeleteAllObjects();
    if (idPoolGroup0 != 0)
    {
        ::operator delete(idPoolGroup0);
        idPoolGroup0 = 0;
    }
    if (idPoolGroup1 != 0)
    {
        ::operator delete(idPoolGroup1);
        idPoolGroup1 = 0;
    }
    if (idPoolGroup2 != 0)
    {
        ::operator delete(idPoolGroup2);
        idPoolGroup2 = 0;
    }
    if (recreatePools)
    {
        CreateIdPools();
    }
}

// From src/World/0x004D6760_WorldDatabase_AddObject.cpp
// FUNCTION: 0x004D6760
unsigned int WorldDatabase::AddObject(unsigned int id, void *obj)
{
    EC::GameObjectProxy *proxy = new EC::GameObjectProxy(id);
    ((Stub *)proxy)->SetDword_0xC(obj);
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
            if (object->vf10() > 1)
            {
                object->DecrementRefCount();
                return;
            }
            erase(id);
            delete object;
        }
    }
}

// FUNCTION: 0x004D68A0
void WorldDatabase::ReleaseObject(GameObject *object, int unused)
{
    ReleaseObjectRef(&object);
}

// From src/World/0x004D68B0_WorldDatabase_ReleaseObjectPtr.cpp
// FUNCTION: 0x004D68B0
void WorldDatabase::ReleaseObjectPtr(unsigned int *slot)
{
    if (*slot != 0)
    {
        ReleaseObject(reinterpret_cast<GameObject *>(*slot), 0);
    }
    *slot = 0;
}
