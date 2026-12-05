// The original translation unit of the object 0x004CC0A0..0x004CEC00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// ECResMan::RIMSource: a RIM archive read in one block by a background task
// (0x004CC1B0..0x004CE970).
#include "PCH/ResourcesPCH.h"
#include "ECResMan.h"
#include "ECResMan/RIMSource.h"
#include "ECResMan/ReadRequest.h"
#include "ECResMan/ResMan.h"
#include "ECMemory/PoolScope.h"
#include "ECMemory/Pools.h"
#include "Multithreading/ThreadManager.h"
#include "Compression.h"
#include "TexManager.h"
#include <limits>

void ProfileLoadTag(int);

extern const unsigned char DAT_00AF0460;

extern ECBase::ECString g_ddsExtension;

namespace ECMemory
{
void __cdecl PopPoolId(unsigned int id) throw();

inline PoolScope::~PoolScope()
{
    PopPoolId(poolId);
}

} // namespace ECMemory

static __forceinline int BeginPool(ECMemory::PoolScope &scope, const unsigned int &id)
{
    scope.poolId = id;
    ECMemory::PushPoolId(scope.poolId);
    return scope.poolId;
}

#include "ECResMan/ResourceSource.h"
#include "ECResMan/NameList.h"

template __declspec(noinline) void std::list<ECBase::ECString>::push_back(const ECBase::ECString &);

extern "C" void __cdecl _invalid_parameter_noinfo();

#include <stddef.h>

namespace
{
typedef ECResMan::ResourceSource RIMResourceSourceLayout;

typedef char RIMResourceSourceOffset_name[offsetof(RIMResourceSourceLayout, name) == 0x4 ? 1 : -1];

typedef char RIMResourceSourceOffset_map[offsetof(RIMResourceSourceLayout, map) == 0x20 ? 1 : -1];

typedef char RIMResourceSourceOffset_list[offsetof(RIMResourceSourceLayout, list) == 0x50 ? 1 : -1];

typedef char RIMResourceSourceOffset_priority[offsetof(RIMResourceSourceLayout, priority) == 0x60 ? 1 : -1];

typedef char RIMResourceSourceOffset_refCount[offsetof(RIMResourceSourceLayout, refCount) == 0x64 ? 1 : -1];

typedef char RIMResourceSourceOffset_closed[offsetof(RIMResourceSourceLayout, closed) == 0x68 ? 1 : -1];

typedef char RIMResourceSourceOffset_open[offsetof(RIMResourceSourceLayout, open) == 0x69 ? 1 : -1];

typedef char RIMResourceSourceOffset_flag6a[offsetof(RIMResourceSourceLayout, flag6a) == 0x6A ? 1 : -1];

typedef char RIMResourceSourceOffset_mutex[offsetof(RIMResourceSourceLayout, mutex) == 0x6C ? 1 : -1];

} // namespace

#include "ECBase/ECString.h"
#include "ECResMan/ErfSource.h"
#include "ResourceArray.h"
#include <new>
#include "CBWCXor.h"
#include "CBWCBlowFish.h"
#include "ECFileAccess/Aliases.h"
#include "dao_vc8_intrin.h"
#include "ECResMan/ReadRequestTask.h"
#include "MD5.h"
#include <string.h>
#include "ECResMan/TypeList.h"
#include "Renderer/SOSemanticOverride.h"
#include "Resource.h"
#include "WStringMap.h"

extern ECBase::ECString g_emptyString;
extern const unsigned int DAT_00AF0444;
extern const unsigned int DAT_00AF0458;
extern const int DAT_00AF0464;

template __declspec(noinline) bool std::vector<Resource>::empty() const;

// FUNCTION: 0x004CC0A0
unsigned int ECResMan::RIMSource::LoadDirectory()
{
    unsigned int count = 0;
    ECBase::ECString *ptr = 0;
    bool ok = ReadHeader(&count, &unpackedSize, &word10C);
    if (ok == 1)
    {
        ptr = new ECBase::ECString[count];
        wstrArr = ptr;
        if (ptr != 0)
        {
            bool r = ReadDirectory(count, ptr);
            if (r == 1)
                open = r;
        }
    }
    if (open == false && file != 0)
    {
        delete file;
        file = 0;
    }
    return count;
}

// FUNCTION: 0x004CC1B0
bool ECResMan::RIMSource::RequestRead(Resource *resource, unsigned int a, unsigned int b, bool wait)
{
    bool result = false;
    if (Lock(false))
    {
        if (!closed && open)
        {
            result = true;
        }
        Unlock();
    }
    return result;
}

// From src/Resources/0x004CC1E0_ECResMan_ResourceSource_GetFileName.cpp
// FUNCTION: 0x004CC1E0
ECBase::ECString ECResMan::ResourceSource::GetFileName()
{
    int pos = (int)name.find_last_of(L"\\:", 0xffffffff);
    if (pos > 0)
    {
        return name.CheckedSubstring(pos + 1, 0xffffffff);
    }
    return name;
}

// FUNCTION: 0x004CC230
void ECResMan::GpuRimName(ECBase::ECString *name)
{
    int start = name->find_last_of(L"\\:", ECBase::ECString::npos);
    if (start >= 0)
    {
        *name = name->CheckedSubstring(start + 1, ECBase::ECString::npos);
    }
    int dot = name->rfind(L'.');
    if (dot >= 0)
    {
        name->Insert(L".gpu", dot);
        return;
    }
    name->Assign(L"");
}

// FUNCTION: 0x004CC2F0
bool ECResMan::IsGpuRimName(const ECBase::ECString *name)
{
    return name->ToLowerAscii().Find(L".gpu.rim", 0) != -1;
}

// the exe folds this trivial body with Stub::ReturnTrue_8 (0x00821560)
bool ECResMan::ResourceSource::Decrypt(void *, unsigned int)
{
    return 1;
}

// FUNCTION: 0x004CC370
bool ECResMan::RIMSource::Inflate()
{
    unsigned int size = unpackedSize;
    unsigned int *destLength = &unpackedSize;
    bool ok = true;
    if (size == 0)
    {
        ptrE8 = ptrEC;
    }
    else
    {
        void *dest;
        if ((word10C & 0x10) == 0)
        {
            dest = ::operator new(size);
        }
        else
        {
            ProfileLoadTag(3);
            dest = ::operator new(*destLength);
            ProfileLoadTag(3);
        }
        if (dest != 0)
        {
            if (Compression::ZlibUncompress(ptrEC, packedSize, dest, destLength))
            {
                ptrE8 = dest;
            }
            else
            {
                ::operator delete(dest);
                ok = false;
            }
        }
        else
        {
            ok = false;
        }
        ::operator delete(ptrEC);
    }
    ptrEC = 0;
    return ok;
}

// FUNCTION: 0x004CC430 Resource::Resource
template void std::_Construct<Resource, Resource>(Resource *, const Resource &);

// FUNCTION: 0x004CC4A0
ResourceArray::Entry *ResourceArray::Copy(Entry *first, Entry *last, Entry *dest)
{
    while (first != last)
    {
        *dest = *first;
        ++first;
        ++dest;
    }
    return dest;
}

// FUNCTION: 0x004CC520
ResourceArray::Entry *ResourceArray::CopyBackward(Entry *first, Entry *last, Entry *dest)
{
    if (first != last)
    {
        do
        {
            --last;
            --dest;
            *dest = *last;
        } while (last != first);
    }
    return dest;
}

// FUNCTION: 0x004CC5A0
bool ECResMan::RIMSource::StartLoad(bool noPendingUser, void *continuationTask, void *continuationStatus)
{
    AddReference();
    flag10E = 1;
    index = 3;
    if (!noPendingUser)
    {
        int n = queuePriority;
        queuePriority = n + 1;
    }
    objF4 = (Multithreading::Task *)continuationTask;
    this->continuationStatus = continuationStatus;
    if (statusTask == 0)
    {
        statusTask = (Multithreading::Task *)new ReadRequest(0);
        flag110 = 1;
    }
    Multithreading::Task *waiter = this;
    return Multithreading::ThreadManager::Get()->QueueTask(waiter, statusTask);
}

// FUNCTION: 0x004CC680
void ECResMan::RIMSource::SetLoadPhase(int phase)
{
    if (statusTask != 0)
    {
        ((ReadRequest *)statusTask)->mutex.Lock(-1);
        loadPhase = phase;
        ((ReadRequest *)statusTask)->mutex.Unlock();
        return;
    }
    loadPhase = phase;
}

// FUNCTION: 0x004CC6D0
int ECResMan::RIMSource::GetLoadPhase()
{
    if (statusTask != 0)
    {
        ((ReadRequest *)statusTask)->mutex.Lock(-1);
        int phase = loadPhase;
        ((ReadRequest *)statusTask)->mutex.Unlock();
        return phase;
    }
    return loadPhase;
}

// FUNCTION: 0x004CC710
void ECResMan::RIMSource::SetManagerState(int status)
{
    ECBase::ECString name = GetFileName();
    Manager()->SetRimState(&name, status);
}

// FUNCTION: 0x004CC7A0
void ECResMan::RIMSource::Pump()
{
    if (!Lock(false))
    {
        return;
    }
    int phase = GetLoadPhase();
    if (phase == 1)
    {
        Execute(s_infinity);
        Unlock();
        return;
    }
    if (phase == 2)
    {
        SetManagerState(2);
    }
    Unlock();
}

// FUNCTION: 0x004CC800
void ECResMan::RIMSource::EndRun()
{
    ResourceSource::RemoveReference();
    if (GetLoadPhase() == 3)
    {
        void *p = &name;
        Manager()->ReleaseSource(*(ECBase::ECString *)p);
    }
}

// FUNCTION: 0x004CC830
bool ECResMan::RIMSource::TryBeginRun(unsigned int *status)
{
    bool ok = true;
    unsigned int code = 0;
    if (statusTask != 0)
    {
        ((ReadRequest *)statusTask)->mutex.Lock(-1);
        code = ((ReadRequest *)statusTask)->status;
        if (flag10F == 0 && loadPhase == 2)
        {
            code = 3;
            ((ReadRequest *)statusTask)->status = 3;
            ok = false;
        }
        else if (flag10F == 0 && loadPhase != 2)
        {
            flag10F = 1;
            ((ReadRequest *)statusTask)->status = 2;
            code = 2;
        }
        else
        {
            ok = false;
        }
        ((ReadRequest *)statusTask)->mutex.Unlock();
        if (ok == true && code == 4)
        {
            ReadRequest *p = (ReadRequest *)statusTask;
            if (p != 0)
            {
                p->mutex.~Mutex();
                ::operator delete(p);
            }
            statusTask = 0;
            SetLoadPhase(3);
        }
    }
    *status = code;
    return ok;
}

// FUNCTION: 0x004CC920
void ResourceArray::Fill(Entry *first, Entry *last, Entry *src)
{
    for (; first != last; ++first)
    {
        *first = *src;
    }
}

// FUNCTION: 0x004CC9A0
ECResMan::RIMSource::~RIMSource()
{
    if (ptrE8 != 0)
    {
        ::operator delete(ptrE8);
        ptrE8 = 0;
    }
    if (ptrEC != 0)
    {
        ::operator delete(ptrEC);
        ptrEC = 0;
    }
    if (wstrArr != 0)
    {
        delete[] wstrArr;
        wstrArr = 0;
    }
    if (objF4 != 0)
    {
        delete objF4;
        objF4 = 0;
    }
    if (flag110 == 1)
    {
        ReadRequest *req = (ReadRequest *)statusTask;
        if (req != 0)
        {
            req->mutex.~Mutex();
            ::operator delete(req);
            statusTask = 0;
        }
    }
    if (file != 0)
    {
        delete file;
        file = 0;
    }
    SetManagerState(0);
}

// FUNCTION: 0x004CCB00
void ECResMan::RIMSource::Close()
{
    if (Lock(false))
    {
        SetManagerState(3);
        Manager()->NotifySourceListeners(0, this);
        if ((word10C & 0x10) == 0)
        {
            ECBase::ECString local(name);
            GpuRimName(&local);
            if (local.size() != 0)
            {
                Manager()->ReleaseRim(local);
            }
        }
        closed = true;
        ErfSource::Close();
        Unlock();
    }
}

// FUNCTION: 0x004CCBE0
bool ECResMan::RIMSource::FinishLoad()
{
    bool done;
    if ((word10C & 0x10) == 0)
    {
        ECBase::ECString local(name);
        GpuRimName(&local);
        if (local.size() != 0)
        {
            if (Manager()->IsRimRegistered(&local) == 1)
            {
                int d = word118;
                void *a = objF4;
                void *b = continuationStatus;
                objF4 = 0;
                continuationStatus = 0;
                flag111 = 0;
                Manager()->LoadRim(&local, flag10E, a, b, -1, word114, d);
            }
        }
    }
    if (objF4 != 0)
    {
        if (flag10E == 1)
        {
            done = Multithreading::ThreadManager::Get()->QueueTask(objF4, (Multithreading::Task *)continuationStatus);
            objF4 = 0;
            continuationStatus = 0;
        }
        else
        {
            objF4->statusTask = (Multithreading::Task *)continuationStatus;
            int r = objF4->Execute(3.4028234663852886e+38f);
            while (r == 2)
            {
                r = objF4->Execute(3.4028234663852886e+38f);
            }
            done = r == 3;
            objF4 = 0;
            continuationStatus = 0;
            flag111 = 0;
        }
    }
    else
    {
        done = true;
    }
    return done;
}

// FUNCTION: 0x004CCDF0
ResourceArray::Entry *ResourceArray::CopyToNew(Entry *first, Entry *last, Entry *dest)
{
    ResourceArray::Entry *start = dest;
    try
    {
        for (; first != last; ++first)
        {
            Entry *cur = dest;
            new (cur) Entry(*first);
            ++dest;
        }
    }
    catch (...)
    {
        while (start != dest)
        {
            start->~Entry();
            ++start;
        }
        throw;
    }
    return dest;
}

// Keep these cursor operations out of line for the archive's texture scan.
// FUNCTION: 0x004CD5E0
__declspec(noinline) void ECResMan::ResourceMap::GetFirst(Cursor &cursor)
{
    if (empty())
    {
        cursor.second = false;
        return;
    }
    cursor.first = begin();
    cursor.second = true;
}

// FUNCTION: 0x004CD610 ECBase::ECHashMap::GetValue
template <>
inline __declspec(noinline) Resource *&ECBase::ECHashMap<ECBase::ECString *, Resource *>::GetValue(Cursor &cursor)
{
    return cursor.second ? cursor.first->second : defaultValue;
}

// FUNCTION: 0x004CD710 std::vector<Resource>::erase

// FUNCTION: 0x004CDA60 std::vector<Resource>::resize
template void std::vector<Resource>::resize(unsigned int, Resource);

int ECResMan::ErfSource::GetSortRank()
{
    return 3;
}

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

// FUNCTION: 0x004CE190
ECResMan::ErfSource::ErfSource()
    : ResourceSource(L"", 0, false), unk8C(0), unk90(0), id(0), cipher(0), key0(0), key1(0), resources(0)
{
}

// FUNCTION: 0x004CE240
int Renderer::SOSemanticOverride::Get()
{
    return 3;
}

// Keep the VC8 pointer assignment out of line, as in the original constructor.
#pragma inline_depth(0)

// FUNCTION: 0x004CE270
ECResMan::RIMSource::RIMSource(void *path, int prio, unsigned char flg) : ErfSource(), Multithreading::Task(3)
{
    name = *(const ECBase::ECString *)path;
    word114 = -1;
    word118 = -1;
    ResourceSource::priority = prio;
    flag6a = flg;
    ptrE8 = 0;
    ptrEC = 0;
    wstrArr = 0;
    objF4 = 0;
    continuationStatus = 0;
    loadPhase = 0;
    blockOffset = 0;
    packedSize = 0;
    unpackedSize = 0;
    word10C = 0;
    flag10E = 1;
    flag10F = 0;
    flag110 = 0;
    flag111 = 1;
    file = 0;
    open = true;
}

#pragma inline_depth()

// FUNCTION: 0x004CE370
void *__stdcall ECResMan::RIMSource::Create(void *path, int priority, int unused, int unused2, unsigned char flag)
{
    return new RIMSource(path, priority, flag);
}

// FUNCTION: 0x004CE5B0
bool ECResMan::RIMSource::ReadBlock()
{
    if (file == 0)
    {
        return false;
    }
    ResourceMap *__restrict blocks = &this->map;
    unsigned int count = blocks->size();
    bool ok = true;
    ECBase::ECString *key;
    if (blockOffset == 0)
    {
        blockOffset = count * 0x48 + 0x20;
        if (count > 0 && wstrArr != 0)
        {
            key = wstrArr;
            Resource *first = (*blocks)[key];
            if (first)
                blockOffset = first->offset;
        }
    }
    int off = blockOffset;
    unsigned int sz = file->Size();
    packedSize = sz - off;
    file->Seek(DAT_00AF0460, off, 0);
    if (unpackedSize > 0)
    {
        ProfileLoadTag(3);
        ptrEC = ::operator new(packedSize);
        ProfileLoadTag(3);
    }
    else
    {
        if ((word10C & 0x10) == 0)
        {
            if (word114 != -1)
            {
                ECMemory::PushPoolId(word114);
                ptrEC = ::operator new(packedSize);
                ECMemory::PopPoolId(word114);
            }
            else
            {
                ptrEC = ::operator new(packedSize);
            }
        }
        else
        {
            if (word118 != -1)
            {
                ECMemory::PushPoolId(word118);
                ptrEC = ::operator new(packedSize);
                ECMemory::PopPoolId(word118);
            }
            else
            {
                ptrEC = ::operator new(packedSize);
            }
        }
    }
    if (ptrEC != 0)
    {
        unsigned int r = file->Read(ptrEC, packedSize, 1);
        if (r != packedSize)
        {
            ::operator delete(ptrEC);
            ptrEC = 0;
            ok = false;
        }
    }
    else
    {
        ok = false;
    }
    if (file != 0)
    {
        delete file;
    }
    file = 0;
    return ok;
}

// FUNCTION: 0x004CE760
void ECResMan::RIMSource::LoadTextures()
{
    if ((word10C & 0x10) == 0 || !Lock(false))
        return;
    if (OpenFile() == true)
    {
        if (ReadBlock() == true && Inflate() == true)
        {
            ResourceMap::Cursor it;
            map.GetFirst(it);
            while (it.second)
            {
                ECBase::ECString *path = map.GetKey(it);
                if (GetFileExtension(path) == g_ddsExtension)
                {
                    Resource *resource = map.GetValue(it);
                    if (resource)
                    {
                        TexManager::TextureManager::TexturePtr *texture =
                            static_cast<TexManager::TextureManager::TexturePtr *>(resource->GetBuffer());
                        if (texture)
                        {
                            char *data = static_cast<char *>(ptrE8) - blockOffset + resource->offset;
                            TexManager::PreloadTexture(texture, data, resource->length);
                        }
                    }
                }
                map.Advance(it);
            }
        }
        ::operator delete(ptrE8);
        ptrE8 = 0;
    }
    Unlock();
}

// FUNCTION: 0x004CE8E0
bool ECResMan::RIMSource::AttachBlock()
{
    ResourceMap::Base &blocks = map;
    unsigned int count = blocks.size();
    if (!Lock(false))
    {
        return true;
    }
    if (count > 0)
    {
        int entry = 0;
        do
        {
            ECBase::ECString *key = wstrArr + entry;
            Resource *block = blocks[key];
            if (block != 0)
            {
                block->AttachMemory(static_cast<char *>(ptrE8) - blockOffset + block->offset, block->length);
            }
            else
            {
                key = wstrArr + entry;
                blocks.erase(key);
            }
            ++entry;
            count = count - 1;
        } while (count != 0);
    }
    Unlock();
    return true;
}

// FUNCTION: 0x004CE970
int ECResMan::RIMSource::Execute(float dt)
{
    volatile unsigned int status;
    {
        ECMemory::PoolScope scope = {BeginPool(scope, (const unsigned int &)unk10[0])};
        status = 0;
        RIMSource *s = this;
        if (!s->TryBeginRun((unsigned int *)&status))
        {
            s->EndRun();
            goto early;
        }
        unsigned int result;
        if (s->Lock(false))
        {
            if (s->GetLoadPhase() == 0)
            {
                const unsigned char rb = s->ReadBlock();
                s->SetLoadPhase((rb == 0) ? 3 : 1);
            }
            if (flag10E && index == 3 && s->GetLoadPhase() == 1)
            {
                index = 7;
            }
            else if (s->GetLoadPhase() == 1)
            {
                bool ok = s->Inflate();
                if (ok)
                    ok = s->AttachBlock();
                if (ok)
                    ok = s->FinishLoad();
                s->SetLoadPhase(ok ? 2 : 3);
            }
            int phase = s->GetLoadPhase();
            if (phase == 2)
            {
                result = 3;
                s->SetManagerState(2);
                goto cleanupBuffer;
            }
            else if (phase == 3)
            {
                result = 5;
                s->SetManagerState(3);
                if (!objF4)
                    goto cleanupBuffer;
                if (word10C & 0x10)
                {
                    s->FinishLoad();
                    goto cleanupBuffer;
                }
                goto cleanupRest;
            }
            else
            {
                result = status;
                if (result != 2)
                    goto cleanupBuffer;
                goto notifyTask;
            }
        cleanupBuffer:
            if (word10C & 0x10)
            {
                ::operator delete(ptrE8);
                ptrE8 = 0;
            }
        cleanupRest:
            delete[] wstrArr;
            wstrArr = 0;
            if (objF4)
                objF4 = 0;
            if (continuationStatus)
            {
                ((ReadRequest *)continuationStatus)->status = 4;
                continuationStatus = 0;
            }
        notifyTask:
            if (statusTask)
            {
                ((ReadRequest *)statusTask)->mutex.Lock(-1);
                if (flag111 == 1)
                    ((ReadRequest *)statusTask)->status = result;
                Multithreading::Mutex *mutex = &((ReadRequest *)statusTask)->mutex;
                flag10F = 0;
                mutex->Unlock();
            }
            s->EndRun();
            s->Unlock();
        }
        else
        {
            result = status;
        }
        if (result == 3)
            Manager()->NotifySourceListeners(1, s);
        return result;
    }
early:
    return status;
}

// Folded with the StringMap cursor advance in FacialAnimationManager.cpp (0x0084CBF0).
inline __declspec(noinline) void ECResMan::ResourceMap::Advance(Cursor &cursor)
{
    Next(cursor);
}

float ECResMan::RIMSource::s_infinity = std::numeric_limits<float>::infinity();

// the exe folds this trivial body with bytes b802000000c3 (0x004CCAE0)
int ECResMan::RIMSource::GetSortRank()
{
    return 2;
}

// the exe folds this trivial body with bytes 32c0c3cccccc (0x005C5E80)
bool ECResMan::RIMSource::vf24()
{
    return 0;
}

// the exe folds this trivial body with bytes b001c20800cc (0x00821560)
bool ECResMan::RIMSource::Decrypt(void *, unsigned int)
{
    return 1;
}

// the exe folds this trivial body with bytes 32c0c20400cc (0x0091FC50)
bool ECResMan::RIMSource::vf28(int)
{
    return 0;
}

// the exe folds this trivial body with bytes 32c0c20800cc (0x00A1C470)
bool ECResMan::RIMSource::Add(void *, unsigned int)
{
    return 0;
}

// From src/Resources/0x004CEB90_Resource_SetName.cpp
// FUNCTION: 0x004CEB90
void Resource::SetName(ECBase::ECString *n)
{
    name = n->ToLowerAscii();
}
