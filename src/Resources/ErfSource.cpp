#include "PCH/ResourcesPCH.h"
#include "dao_vc8_intrin.h"
#include "CBWCBlowFish.h"

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0458;

#include "ECResMan/ErfSource.h"
#include "ECResMan/ReadRequestTask.h"
#include "Multithreading/ThreadManager.h"
#include "MD5.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "ECResMan/ResMan.h"
#include "ECResMan/TypeList.h"

extern const int DAT_00AF0464;

extern const unsigned char DAT_00AF0460;

template __declspec(noinline) bool std::vector<Resource>::empty() const;

static __forceinline unsigned int GetLength(const Resource *r)
{
    return r->length;
}

static __forceinline unsigned int GetFileSize(const Resource *r)
{
    return r->fileSize;
}

static __forceinline void SetLength(Resource *r, unsigned int n)
{
    r->length = n;
}

static __forceinline void SetFileSize(Resource *r, unsigned int n)
{
    r->fileSize = n;
}

// FUNCTION: 0x004D03D0
bool ECResMan::ErfSource::ReadHeader(unsigned int *outCount, unsigned int *outUnused, unsigned short *outFlags)
{
    wchar_t magic[8];
    struct Header20
    {
        wchar_t magic[8];
        unsigned int data[4];
    } h20;
    struct Header22
    {
        wchar_t magic[8];
        unsigned int data[10];
    } h22;
    bool result = false;
    *outCount = 0;
    *outUnused = 0;
    *outFlags = 0;
    if (Lock(false))
    {
        if (file != 0)
        {
            if (file->Read(magic, 0x10, 1) == 0x10)
            {
                if (wcsncmp(magic, L"ERF V2.0", 8) == 0)
                {
                    if (file->Read(h20.data, 0x10, 1) == 0x10)
                    {
                        *outCount = h20.data[0];
                        int dot = (int)name.find_last_of(L".", 0xffffffff);
                        if (dot > 0)
                        {
                            int prev = (int)name.find_last_of(L".", dot - 1);
                            if (prev > 0)
                            {
                                if (name.CheckedSubstring(prev, dot - prev).ToLowerAscii().operator==(L".gpu"))
                                    *outFlags |= 0x10;
                            }
                        }
                        result = true;
                    }
                }
                else if (wcsncmp(magic, L"ERF V2.2", 8) == 0)
                {
                    if (file->Read(h22.data, 0x28, 1) == 0x28)
                    {
                        *outCount = h22.data[0];
                        int dot = (int)name.find_last_of(L".", 0xffffffff);
                        if (dot > 0)
                        {
                            int prev = (int)name.find_last_of(L".", dot - 1);
                            if (prev > 0)
                            {
                                if (name.CheckedSubstring(prev, dot - prev).ToLowerAscii().operator==(L".gpu"))
                                    *outFlags |= 0x10;
                            }
                        }
                        *(volatile int *)&unk90 = h22.data[4];
                        *(volatile int *)&id = h22.data[5];
                        *(volatile int *)&unk8C = 1;
                        ((volatile unsigned *)keyCheck)[0] = h22.data[6];
                        ((volatile unsigned *)keyCheck)[1] = h22.data[7];
                        ((volatile unsigned *)keyCheck)[2] = h22.data[8];
                        ((volatile unsigned *)keyCheck)[3] = h22.data[9];
                        _ReadWriteBarrier();
                        if (cipher != 0)
                        {
                            ::operator delete(cipher);
                            cipher = 0;
                        }
                        unsigned int kind = unk90 & 0xf0;
                        switch (kind)
                        {
                        case 0:
                            result = true;
                            break;
                        case 0x10:
                            cipher = new CBWCXor();
                            result = true;
                            break;
                        case 0x20:
                            cipher = new CBWCBlowFish();
                            result = true;
                            break;
                        }
                    }
                }
            }
        }
        Unlock();
    }
    return result;
}

// FUNCTION: 0x004D0790
bool ECResMan::ErfSource::Decrypt(void *bytes, unsigned int size)
{
    if (cipher != 0)
    {
        unsigned char flag;
        unsigned int count;
        if (!cipher->SetKey(&key0, 8, &flag))
            return false;
        count = 0;
        cipher->DecryptInPlace(bytes, size, &count, &flag);
        if (count != size)
            return false;
    }
    return true;
}

template <>
inline bool std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::empty() const
{
    return (_Mysize == 0);
}

// FUNCTION: 0x004D0800
bool ECResMan::ErfSource::OpenFile()
{
    flag = false;
    if (!name.empty())
    {
        ECBase::ECString path = ECFileAccess::Aliases::Get()->Path(name);
        int disposition = 1;
        if (name.EndsWithNoCase(L".rim", 4))
            disposition = 0;
        file = new ECFileAccess::FileAccess(path, DAT_00AF0444, DAT_00AF0458, disposition);
    }
    ECFileAccess::FileAccess *f = file;
    return f != 0 && f->handle != INVALID_HANDLE_VALUE;
}

// FUNCTION: 0x004D0930
bool ECResMan::ErfSource::RequestRead(Resource *resource, unsigned int a, unsigned int b, bool immediate)
{
    bool result = false;
    if (Lock(false))
    {
        if (resource != 0 && !closed && open && file != 0)
        {
            ReadRequestTask *waiter = (ReadRequestTask *)ReadRequestTask::CreateForFile(file, a, 1, b);
            void *task = resource->GetReadRequest();
            if (immediate)
            {
                waiter->statusTask = (Multithreading::Task *)task;
                waiter->Execute(0.0f);
            }
            else
            {
                ((Multithreading::ThreadManager *)Multithreading::ThreadManager::Get())
                    ->QueueTask((Multithreading::Task *)waiter, (Multithreading::Task *)task);
            }
            result = true;
        }
        Unlock();
    }
    return result;
}

// FUNCTION: 0x004D09D0
bool ECResMan::ErfSource::SetKeyFromPassword(void *password)
{
    MD5 md5;
    char local[16];
    memset(local, 0, 16);
    if (((int *)password)[5] != 0)
    {
        md5.HashString((WString *)password, (unsigned char *)local);
    }
    bool result = true;
    int i = 0;
    do
    {
        unsigned char c = ((unsigned char *)local)[i];
        if (c != keyCheck[i])
            goto fail;
        i = i + 1;
    } while (i < 16);
    if (cipher != 0)
    {
        unsigned long long v = ((ECBase::ECString *)password)->ToInt64();
        key0 = (int)v;
        key1 = (int)(v >> 32);
        if (v != 0)
        {
            result = true;
        }
        else
        {
        fail:
            result = false;
        }
    }
    return result;
}

// FUNCTION: 0x004D0A90 ECBase::ECDynArray<Resource>::operator[]
template __declspec(noinline) Resource &ECBase::ECDynArray<Resource>::operator[](unsigned int i);

// FUNCTION: 0x004D0AD0 ECBase::ECHashMap::Previous

// FUNCTION: 0x004D0B30 ECBase::ECHashMap::erase

// FUNCTION: 0x004D0BB0
ECResMan::ErfSource::~ErfSource()
{
    if (file != 0)
    {
        delete file;
        file = 0;
    }
    if (cipher != 0)
    {
        ::operator delete(cipher);
        cipher = 0;
    }
}

// FUNCTION: 0x004D0C80
template <> void ECBase::ECDynArray<Resource>::Clear(bool release)
{
    if (release)
    {
        clear();
        std::vector<Resource>().swap(*this);
    }
    else if (InlineSize() != 0)
    {
        resize(0);
    }
}

// FUNCTION: 0x004D0D70
bool ECResMan::ErfSource::Empty(bool a, bool b)
{
    bool all = true;
    if (!Lock(true))
        return true;
    if (closed && open)
    {

        ResourceMap::Cursor old;
        ResourceMap::Cursor it = map.First();
        if (it.second)
        {
            do
            {
                Resource *resource = map.GetValue(it);
                old.first = it.first;
                old.second = it.second;
                map.Next(it);
                if (resource && (resource->referenceCount <= 0 || resource->UpdateLoadState() == 1))
                {
                    map.erase(&old);
                    resource->ReplaceBuffer(0, 0, 0);
                }
                else if (!resource)
                {
                    map.erase(&old);
                }
                else
                {
                    all = false;
                }
            } while (it.second);
            if (!all)
                goto unlock;
        }
        resources.Clear(false);
    }
unlock:
    Unlock();
    return true;
}

// FUNCTION: 0x004D0EC0
void ECResMan::ErfSource::Close()
{
    closed = true;
    bool all = true;

    ResourceMap::Cursor it;
    ResourceMap::Cursor old;
    map.Last(&it);
    if (it.second)
    {
        do
        {
            Resource *resource = map.GetValue(it);
            if (resource)
            {
                int canDelete = 1;
                if (resource->referenceCount > 0)
                    canDelete = resource->UpdateLoadState();
                if (canDelete == 1)
                {
                    old.first = it.first;
                    old.second = it.second;
                    map.Previous(&it);
                    map.erase(&old);
                    resource->ReplaceBuffer(0, 0, 0);
                }
                else
                {
                    map.Previous(&it);
                    all = false;
                }
            }
        } while (it.second);
        if (!all)
            return;
    }
    resources.Clear(false);
}

struct ErfRow20
{
    wchar_t name[32];
    unsigned int offset;
    unsigned int storedSize;
};

struct ErfRow22
{
    wchar_t name[32];
    unsigned int offset;
    unsigned int storedSize;
    unsigned int unpackedSize;
};

// Defined in src/Resources/RIMSource.cpp.
template <>
std::pair<ECResMan::ResourceMap::iterator, bool> ECResMan::ResourceMap::_Mybase::insert(
    const ECResMan::ResourceMap::value_type &);

static __forceinline bool TryInsert(ECResMan::ResourceMap &map, ECBase::ECString *key, Resource *value)
{
    return map.insert(ECResMan::ResourceMap::value_type(key, value)).second == 1;
}

static __forceinline void WriteOffset(Resource *resource, unsigned int value)
{
    resource->offset = value;
}

static __forceinline void WriteLength(Resource *resource, unsigned int value)
{
    resource->length = value;
}

static __forceinline void WriteFileSize(Resource *resource, unsigned int value)
{
    resource->fileSize = value;
}

// FUNCTION: 0x004D1040
bool ECResMan::ErfSource::ReadDirectory(unsigned int count, ECBase::ECString *entries)
{
    bool ok = false;
    ResMan *manager = Manager();
    switch (unk8C)
    {
    case 0: {
        ErfRow20 *rows = new ErfRow20[count];
        if (rows)
        {
            if (file->Read(rows, count * sizeof(ErfRow20), 1) == count * sizeof(ErfRow20))
            {
                ok = true;
                resources.resize(count);
                unsigned int written = 0;
                const ErfRow20 *cursor = rows;
                for (unsigned int i = 0; i < count; ++i, ++cursor)
                {
                    ECBase::ECString name = ECBase::ECString(cursor->name, 32).ToLowerAscii();
                    resources.GetOrDefault(i)->SetName(&name);
                    WriteOffset(resources.GetOrDefault(i), cursor->offset);
                    WriteLength(resources.GetOrDefault(i), cursor->storedSize);
                    WriteFileSize(resources.GetOrDefault(i), cursor->storedSize);
                    resources.GetOrDefault(i)->source = this;
                    if (TryInsert(map, &resources.GetOrDefault(i)->name, resources.GetOrDefault(i)))
                    {
                        if (entries != 0)
                            entries[written++] = resources[i].name;
                        manager->NotifyResourceChanged(&resources.GetOrDefault(i)->name);
                        reinterpret_cast<TypeList &>(list).AddUnique(&name.Right(3).ToLowerAscii());
                    }
                }
            }
            delete[] rows;
        }
        break;
    }
    case 1: {
        ErfRow22 *rows = new ErfRow22[count];
        if (rows)
        {
            if (file->Read(rows, count * sizeof(ErfRow22), 1) == count * sizeof(ErfRow22))
            {
                ok = true;
                resources.resize(count);
                unsigned int written = 0;
                const ErfRow22 *cursor = rows;
                for (unsigned int i = 0; i < count; ++i, ++cursor)
                {
                    ECBase::ECString name = ECBase::ECString(cursor->name, 32).ToLowerAscii();
                    resources.GetOrDefault(i)->SetName(&name);
                    WriteOffset(resources.GetOrDefault(i), cursor->offset);
                    WriteLength(resources.GetOrDefault(i), cursor->unpackedSize);
                    WriteFileSize(resources.GetOrDefault(i), cursor->storedSize);
                    resources.GetOrDefault(i)->source = this;
                    if (TryInsert(map, &resources.GetOrDefault(i)->name, resources.GetOrDefault(i)))
                    {
                        if (entries != 0)
                            entries[written++] = resources[i].name;
                        manager->NotifyResourceChanged(&resources.GetOrDefault(i)->name);
                        reinterpret_cast<TypeList &>(list).AddUnique(&name.Right(3).ToLowerAscii());
                    }
                }
            }
            delete[] rows;
        }
        break;
    }
    }
    return ok;
}

// FUNCTION: 0x004D16B0
bool ECResMan::ErfSource::LoadDirectory()
{
    bool result = false;
    if (resources.empty())
    {
        unsigned int count = 0;
        unsigned int unused = 0;
        unsigned int flags = 0;
        ResMan *mgr = Manager();
        if (mgr->Lock(0))
        {
            if (file != 0)
            {
                if (file->Seek(DAT_00AF0460, 0, 0) == 0)
                {
                    if (ReadHeader(&count, &unused, (unsigned short *)&flags) == 1)
                    {
                        result = ReadDirectory(count, 0);
                    }
                }
            }
            mgr->UnindexSourceByType(this);
            mgr->IndexSourceByType(this);
            mgr->NotifySourceListeners(0, this);
            mgr->Unlock();
        }
    }
    return result;
}

// FUNCTION: 0x004D1780
bool ECResMan::ErfSource::Add(void *param_1, unsigned int size)
{
    bool result = false;
    if (Lock(false))
    {
        if (!closed)
        {
            ECBase::ECString *inputName = static_cast<ECBase::ECString *>(param_1);
            Resource *resource = Manager()->ReturnZero_16(inputName, &name, DAT_00AF0464, 0);
            if (resource != 0)
            {
                result = true;
                ECBase::ECString lowered = inputName->ToLowerAscii();
                void *key = &lowered;
                Resource *found = *map.Find(reinterpret_cast<ECBase::ECString *&>(key));
                if (found == 0)
                {
                    ECBase::ECDynArray<Resource> *vec = &resources;
                    unsigned int index = vec->InlineSize();
                    vec->resize(index + 1);
                    (*vec)[index].SetName(&lowered);
                    (*vec)[index].offset = (unsigned int)-1;
                    key = (void *)resource->length;
                    (*vec)[index].length = (unsigned int)key;
                    key = (void *)resource->fileSize;
                    (*vec)[index].fileSize = (unsigned int)key;
                    (*vec)[index].source = this;
                    key = &(*vec)[index];
                    ECBase::ECString *elemName = &(*vec)[index].name;
                    map.Add(elemName, reinterpret_cast<Resource *&>(key));
                    flag = true;
                    reinterpret_cast<TypeList *>(&list)->AddUnique(&lowered.Right(3).ToLowerAscii());
                }
                else
                {
                    ReplaceBufferIfValid(found, GetLength(resource), GetFileSize(resource), 0);
                    found->SetName(&lowered);
                    found->offset = (unsigned int)-1;
                    SetLength(found, resource->length);
                    SetFileSize(found, resource->fileSize);
                    found->source = this;
                }
                Manager()->ReleaseResource(resource);
            }
        }
        Unlock();
    }
    return result;
}

// FUNCTION: 0x004D19D0
ECResMan::ErfSource::ErfSource(void *name, unsigned int arg2, unsigned int arg3)
    : ResourceSource(*(const ECBase::ECString *)name, arg2, (unsigned char)arg3), unk8C(0), unk90(0), id(0), cipher(0),
      key0(0), key1(0), resources(0)
{
    if (OpenFile() == 1)
    {
        arg3 = 0;
        arg2 = 0;
        name = 0;
        if (ReadHeader(&arg3, &arg2, (unsigned short *)&name) == 1 && arg2 == 0)
        {
            if (unk90 != 0)
            {
                if (EclipseGame::Get() != 0)
                {
                    if (EclipseGame::Get()->GetOnlineFeatures()->UnlockErfSource(this))
                    {
                        if (ReadDirectory(arg3, 0) == 1)
                            open = true;
                    }
                    else
                    {
                        open = true;
                    }
                }
            }
            else
            {
                if (ReadDirectory(arg3, 0) == 1)
                    open = true;
            }
        }
        if (open)
            return;
    }
    if (file != 0)
    {
        delete file;
        file = 0;
    }
}

// FUNCTION: 0x004D1B00
void *__stdcall ECResMan::ErfSource::Create(void *a, void *b, void *c, void *d, void *e)
{
    return new ECResMan::ErfSource(a, (unsigned int)b, (unsigned int)e);
}
