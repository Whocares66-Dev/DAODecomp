// The original translation unit of the object 0x004D5530..0x004D68D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Resources.h"
#include "EclipseGame.h"
#include "CClientExoApp.h"
#include "ECResMan/ResourceSource.h"
#include <stddef.h>

namespace
{
typedef Resources StdLayoutClass0;

typedef char StdOffset0_resource[offsetof(StdLayoutClass0, resource) == 0x0 ? 1 : -1];

} // namespace

// Literal temporaries use integer storage to preserve VC8's original /GS
// classification.
class ResourceStringTemporary
{
    int storage[7];

  public:
    __forceinline ResourceStringTemporary(const wchar_t *const &text)
    {
        reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString(text);
    }
    __forceinline ~ResourceStringTemporary()
    {
        reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::~ECString();
    }
    __forceinline ECBase::ECString *operator&()
    {
        return reinterpret_cast<ECBase::ECString *>(storage);
    }
};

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

#include "Map.h"
#include <string>
#include "IAreaLayout.h"
#include "EC/ChunkManager.h"
#include "EC/CExteriorChunk.h"
#include "ECBase/ECStaticArray.h"
#include "Core/Vector.h"
#include "CCArea.h"

template <> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_string();

class GameObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void Release();
    virtual unsigned int GetRefCount();
    virtual void Delete(int flags);
    virtual unsigned int GetId();
};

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
int Resources::LockSource()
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
int Resources::UnlockSource()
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
            ResourceStringTemporary name(L".rim");
            bool r = w->name.EndsWithNoCase(*reinterpret_cast<const ECBase::ECString *>(&name), 4);
            return r;
        }
    }
    return false;
}

// From src/Resources/0x004D56D0_Resources_Data.cpp
// FUNCTION: 0x004D56D0
void *Resources::Data()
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
    ECBase::ECString *str = (ECBase::ECString *)&name;
    switch (state)
    {
    case 0:
        str->Assign(L"Not Loaded");
        break;
    case 1:
        str->Assign(L"Loading");
        break;
    case 2:
        str->Assign(L"Loaded");
        break;
    case 3:
        str->Assign(L"Error On Load");
        break;
    }
    return result;
}

// From src/Resources/0x004D57B0_Resources_Size.cpp
// FUNCTION: 0x004D57B0
int Resources::Size()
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
            void *r = resource;
            ECResMan::Manager()->ReleaseResource(r);
            UnlockSource();
            resource = 0;
        }
    }
}

// FUNCTION: 0x004D5890
inline __declspec(noinline) Resources::~Resources()
{
    Release();
}

// From src/Resources/0x004D58A0_Resources_Assign.cpp
// FUNCTION: 0x004D58A0
void Resources::Assign(void *other)
{
    if (*(Resource **)other != resource)
    {
        if (resource != 0)
            Release();
        resource = *(Resource **)other;
        if ((unsigned char)LockSource())
        {
            resource->AddReference();
            UnlockSource();
        }
    }
}

// From src/Resources/0x004D58E0_Resources_Resources_copy.cpp
// FUNCTION: 0x004D58E0
__declspec(noinline) Resources::Resources(const Resources &other)
{
    resource = 0;
    Assign(const_cast<Resources *>(&other));
}

// From src/Resources/0x004D5900_Resources_operator.cpp
// FUNCTION: 0x004D5900
Resources &Resources::operator=(const Resources &other)
{
    Assign(const_cast<Resources *>(&other));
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
    this->wrapped = 0;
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
    this->idPoolGroup0 = new IdPool(1, 0x3fffffff);
    this->idPoolGroup1 = new IdPool(0x40000000, 0x7fffffff);
    this->idPoolGroup2 = new IdPool(0x80000000, 0xfffffffe);
}

// From src/World/0x004D5A20_WorldDatabase_IdPool_Save.cpp
// FUNCTION: 0x004D5A20
void WorldDatabase::IdPool::Save(Gff4::BlockRef *writer, unsigned int group)
{
    writer->SetUInt32(0x4075, &group);
    writer->SetUInt32(0x4076, &this->lastGiven);
}

// From src/Resources/0x004D5A50_Resources_FindNoWait.cpp
// FUNCTION: 0x004D5A50
void *Resources::FindNoWait(void *out, void *name, unsigned int mode)
{
    volatile int guard = 0;
    void *value = 0;
    if (((ResName *)name)->unk14 != 0)
    {
        value = ECResMan::Manager()->FindResource(name, (void *)mode, 0, false);
    }
    static_cast<Resources *>(out)->Resources::Resources(static_cast<Resource *>(value));
    return out;
}

// From src/Resources/0x004D5A90_Resources_FindFast.cpp
// FUNCTION: 0x004D5A90
void *Resources::FindFast(void *out, void *name)
{
    volatile int slot = 0;
    void *result = 0;
    if (((ECBase::ECString *)name)->size() != 0)
    {
        int type = DAT_00AF0464;
        ECResMan::ResMan *mgr = ECResMan::Manager(name, type, 0, 1);
        result = mgr->FindResource();
    }
    static_cast<Resources *>(out)->Resources::Resources(static_cast<Resource *>(result));
    return out;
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

// From src/Resources/0x004D5BA0_Resources_Find.cpp
// FUNCTION: 0x004D5BA0
Resources Resources::Find(void *name, unsigned int mode)
{
    bool graphics = Multithreading::GetCurrentThreadId() == g_graphicsThreadId;
    if (graphics && g_clientExoApp)
    {
        if (g_clientExoApp->GetGameMode() == 0 || g_clientExoApp->GetGameMode() == 1)
            return FindFast(name);
    }
    Resources local = FindNoWait(name, mode);
    if (local.resource != 0)
        WaitLoaded(&local);
    return local;
}

// From src/World/0x004D5CD0_WorldDatabase_IdPool_Load.cpp
// FUNCTION: 0x004D5CD0
void WorldDatabase::IdPool::Load(void *saveStruct)
{
    unsigned int v = ((Gff4::BlockRef *)saveStruct)->GetRawDword(0x4076, &this->lastGiven);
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
                outIds.push_back(object->GetId());
            }
            Next(cursor);
        } while (cursor.second);
    }
    return true;
}

static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int v)
{
    t.AddField(id, Gff4::FieldType(v));
}

// From src/World/0x004D64C0_WorldDatabase_IdPool_DefineSaveStruct.cpp
// FUNCTION: 0x004D64C0
int WorldDatabase::IdPool::DefineSaveStruct(Gff4::RootedFile *r)
{
    Gff4::Template local(0x45424457);
    AddFieldInline(local, 0x4075, 4);
    AddFieldInline(local, 0x4076, 4);
    return r->AddTemplate(&local);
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
        static_cast<EC::WDObject *>(proxy)->SetId(id);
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
void WorldDatabase::ReleaseObjectRef(GameObject **slot)
{
    if (*slot != 0)
    {
        unsigned int count = (*slot)->GetRefCount();
        if (count > 1)
        {
            (*slot)->Release();
            return;
        }
        unsigned int id = (*slot)->GetId();
        this->erase(id);
        if (*slot != 0)
        {
            (*slot)->Delete(1);
        }
        *slot = 0;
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
