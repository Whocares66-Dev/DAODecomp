// ECResMan::RIMSource: a RIM archive read in one block by a background task
// (0x004CC1B0..0x004CE970).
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

namespace stdext
{
} // namespace stdext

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

// Folded with the StringMap cursor advance in FacialAnimationManager.cpp.
// FUNCTION: 0x0084CBF0
inline __declspec(noinline) void ECResMan::ResourceMap::Advance(Cursor &cursor)
{
    Next(cursor);
}

// FUNCTION: 0x004CD610 ECBase::ECHashMap::GetValue
template <>
inline __declspec(noinline) Resource *&ECBase::ECHashMap<ECBase::ECString *, Resource *>::GetValue(Cursor &cursor)
{
    return cursor.second ? cursor.first->second : defaultValue;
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
