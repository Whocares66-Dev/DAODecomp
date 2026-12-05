// The original translation unit of the object 0x004BE890..0x004BF0B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Resource.h"
#include "ECMemory/ECMemory.h"
#include "ECResMan/ReadRequest.h"
#include "ECResMan/ResMan.h"
#include "ECResMan/ResourceSource.h"
#include "ECResMan/RIMSource.h"
#include "WStringMap.h"
#include <string.h>
#undef Yield

namespace Multithreading
{
void Yield();

unsigned int GetCurrentThreadId();

} // namespace Multithreading

namespace ECResMan
{
ECBase::ECString GetFileExtension(ECBase::ECString *path);

}

extern unsigned int g_streamingThreadId;

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)
#include <wchar.h>

// FUNCTION: 0x004BE890
Resource::Resource()
    : source(0), bytes(0), request(0), offset(0xffffffff), fileSize(0xffffffff), length(0xffffffff), state(0)
{
    referenceCount = 0;
    markedForRemoval = 0;
    hasReplacementBuffer = false;
    borrowed = false;
    read = false;
}

// FUNCTION: 0x004BE8D0
void Resource::AddReference()
{
    referenceCount += 1;
}

// FUNCTION: 0x004BE8E0
void *Resource::GetReadRequest()
{
    if (request == 0)
    {
        request = new ECResMan::ReadRequest(this);
    }
    return request;
}

// FUNCTION: 0x004BE950
void Resource::ReadOnFirstUse()
{
    if (read)
    {
        return;
    }
    if (!source->Lock(false))
    {
        return;
    }
    if (source->Decrypt(bytes, fileSize))
    {
        char raw[8];
        void **out = (void **)raw;
        out[0] = 0;
        out[1] = 0;
        ECBase::ECString ext = ECResMan::GetFileExtension(&name);
        ResourceProcessor *proc = (ResourceProcessor *)FindProcessor(&ext);
        if (proc == 0)
        {
            state = 2;
        }
        else
        {
            void *o1 = 0;
            void *o2 = 0;
            if (proc->Process(bytes, fileSize, this, &o1, &o2) == 1)
            {
                if (!proc->InPlace())
                {
                    if (!borrowed)
                    {
                        void *old = bytes;
                        ::operator delete(old);
                    }
                    bytes = o1;
                }
                state = 2;
            }
            else
            {
                state = 3;
            }
        }
    }
    else
    {
        state = 3;
    }
    ECResMan::ResourceSource *src = source;
    read = true;
    src->Unlock();
}

// FUNCTION: 0x004BEA90
void Resource::FreeReadRequest()
{
    ECResMan::ReadRequest *req = request;
    request = 0;
    req->mutex.Unlock();
    if (req != 0)
    {
        req->mutex.~Mutex();
        ::operator delete(req);
    }
}

// FUNCTION: 0x004BEAC0
Resource::~Resource()
{
    if (request != 0)
    {
        request->mutex.Lock(-1);
        // A pending read (state 1 or 2) is told to cancel (4) and left to its
        // reader; any other is freed here. The flag tested twice gives the
        // exe's block order (FreeReadRequest out of line after the delete
        // path) and the local the unlock's reload through eax.
        bool pending = request->status == 1 || request->status == 2;
        if (pending)
        {
            request->status = 4;
        }
        if (!pending)
        {
            FreeReadRequest();
        }
        else
        {
            ECResMan::ReadRequest *pendingRequest = request;
            pendingRequest->mutex.Unlock();
        }
    }
    if (!borrowed)
    {
        if (bytes != 0)
        {
            ::operator delete(bytes);
            bytes = 0;
        }
    }
    else if (state == 2 && bytes != 0)
    {
        ResourceProcessor *proc = (ResourceProcessor *)FindProcessor(&ECResMan::GetFileExtension(&name));
        if (proc != 0)
        {
            proc->Release(bytes, length, this);
            if (!proc->InPlace())
            {
                bytes = 0;
            }
        }
    }
}

// FUNCTION: 0x004BEBC0
int Resource::UpdateLoadState()
{
    if (state == 1)
    {
        ECResMan::ResourceSource *this_00 = source;
        if (this_00->Lock(false))
        {
            if (request != 0)
            {
                if (request->mutex.Lock(0))
                {
                    switch (request->status)
                    {
                    case 3:
                        state = 2;
                        FreeReadRequest();
                        break;
                    case 1:
                    case 2:
                        state = 1;
                        break;
                    case 5:
                        state = 3;
                        FreeReadRequest();
                        break;
                    case 0:
                    case 4:
                        state = 0;
                        break;
                    }
                    if (request != 0)
                    {
                        request->mutex.Unlock();
                        this_00->Unlock();
                        return state;
                    }
                }
            }
            else
            {
                if (this_00->GetSortRank() == 2 && !this_00->closed)
                {
                    if (g_streamingThreadId == -1 ||
                        Multithreading::GetCurrentThreadId() == (unsigned int)g_streamingThreadId)
                    {
                        ((ECResMan::RIMSource *)source)->Pump();
                        this_00->Unlock();
                        return state;
                    }
                }
                else
                {
                    state = 0;
                }
            }
            this_00->Unlock();
        }
        int r = state;
        _ReadWriteBarrier();
        return r;
    }
    return *(volatile int *)&state;
}

// FUNCTION: 0x004BECD0
void Resource::StartLoad(int a, int b, bool wait)
{
    ECResMan::ResourceSource *src = source;
    if (!src->closed && state != 1 && state != 2 && length > 0)
    {
        state = 1;
        if (offset != 0xffffffff)
        {
            if (src->RequestRead(this, a, b, wait) != true)
            {
                state = 3;
            }
        }
        else
        {
            Resource *other = ECResMan::Manager()->ReturnZero_16(this, &src->name, a, 0);
            if (other != this && other != 0)
            {
                int r = other->UpdateLoadState();
                while (r == 1)
                {
                    ECResMan::Manager()->Unlock();
                    Multithreading::Yield();
                    ECResMan::Manager()->Lock(0);
                    r = other->UpdateLoadState();
                }
                r = other->UpdateLoadState();
                if (r == 2)
                {
                    void *dst = ::operator new(other->length);
                    bytes = dst;
                    if (dst != 0)
                    {
                        memcpy(dst, other->bytes, other->length);
                        state = 2;
                        return;
                    }
                }
            }
            state = 3;
        }
    }
}

// FUNCTION: 0x004BEDE0
bool Resource::FreeWhenUnused()
{
    bool result = false;
    if (source->Lock(false))
    {
        if (referenceCount == 0 && !borrowed)
        {
            if (request != 0)
            {
                request->mutex.Lock(-1);
                int st = request->status;
                if (st == 1 || st == 2)
                {
                    ECResMan::ReadRequest *r = request;
                    r->status = 4;
                    r = request;
                    r->mutex.Unlock();
                    request = 0;
                    (void)st;
                }
                else
                {
                    FreeReadRequest();
                    delete[] (unsigned char *)bytes;
                    bytes = 0;
                    hasReplacementBuffer = false;
                    state = 0;
                }
            }
            if (state == 2)
            {
                if (bytes != 0)
                {
                    ResourceProcessor *p;
                    ECBase::ECString ext = ECResMan::GetFileExtension(&name);
                    p = (ResourceProcessor *)Resource::FindProcessor(&ext);
                    if (p != 0 && read)
                    {
                        p->Release(bytes, length, this);
                        if (!p->InPlace())
                        {
                            bytes = 0;
                        }
                    }
                    delete[] (unsigned char *)bytes;
                    bytes = 0;
                }
                state = 0;
                read = false;
                hasReplacementBuffer = false;
            }
            result = true;
        }
        source->Unlock();
    }
    return result;
}

// FUNCTION: 0x004BEF40
bool Resource::ReplaceBuffer(unsigned int length, unsigned int fileSize, void *newBytes)
{
    int st;
    bool result = false;
    st = UpdateLoadState();
    while (st == 1)
    {
        ECResMan::Manager()->Unlock();
        Multithreading::Yield();
        ECResMan::Manager()->Lock(0);
        st = UpdateLoadState();
    }
    if (source->Lock(false))
    {
        if (referenceCount == 0 && !borrowed)
        {
            result = true;
            this->fileSize = fileSize;
            this->length = length;
            markedForRemoval = 0;
            ECMemory::Free(bytes);
            bytes = newBytes;
            if (newBytes != 0)
            {
                hasReplacementBuffer = true;
                read = false;
                ReadOnFirstUse();
            }
            else
            {
                hasReplacementBuffer = false;
                state = 0;
            }
        }
        source->Unlock();
    }
    return result;
}

// FUNCTION: 0x004BF010
void Resource::DropReference()
{
    if (referenceCount > 0)
    {
        referenceCount = referenceCount - 1;
    }
    if (referenceCount == 0)
    {
        FreeWhenUnused();
    }
}

// FUNCTION: 0x004BF030
void Resource::AttachMemory(void *data, unsigned int size)
{
    FreeWhenUnused();
    this->bytes = data;
    this->length = size;
    this->fileSize = size;
    this->borrowed = true;
    ReadOnFirstUse();
    this->request = 0;
}

// FUNCTION: 0x004BF060
void *Resource::GetBuffer()
{
    if (UpdateLoadState() == 2)
    {
        ReadOnFirstUse();
        if (UpdateLoadState() == 2)
        {
            return bytes;
        }
    }
    return 0;
}

// FUNCTION: 0x004BF090 swprintf
int dao_emit_swprintf(wchar_t *buffer, const wchar_t *format)
{
    return swprintf(buffer, format);
}

// FUNCTION: 0x004CC430 Resource::Resource
template void std::_Construct<Resource, Resource>(Resource *, const Resource &);

// FUNCTION: 0x004E6550
bool ECResMan::ResourceSource::ReplaceBufferIfValid(Resource *resource, unsigned int a, unsigned int b, unsigned int c)
{
    if (resource != 0)
    {
        return resource->ReplaceBuffer(a, b, (void *)c);
    }
    return false;
}

// FUNCTION: 0x004E6F30
void *Resource::FindProcessor(void *extension)
{
    return s_processors.GetOrDefault(*static_cast<const ECBase::ECString *>(extension));
}

struct DeletingResourceProcessorMap : public WStringMap<ResourceProcessor *>
{
    __declspec(noinline) void EraseAndDelete(const ECBase::ECString &key);
};

// FUNCTION: 0x004E6F50
__declspec(noinline) void DeletingResourceProcessorMap::EraseAndDelete(const ECBase::ECString &key)
{
    Map::iterator it;
    it = map.find(key);
    if (it != map.end())
    {
        delete it->second;
        map.erase(it);
    }
}

// FUNCTION: 0x004E6FC0
void Resource::RegisterProcessor(const void *extension, void *processor)
{
    const ECBase::ECString &key = *static_cast<const ECBase::ECString *>(extension);
    if (s_processors.map.find(key) != s_processors.map.end())
    {
        static_cast<DeletingResourceProcessorMap &>(s_processors).EraseAndDelete(key);
    }
    if (processor != 0)
    {
        s_processors.Insert(key, reinterpret_cast<ResourceProcessor *const &>(processor));
    }
}

WStringMap<ResourceProcessor *> Resource::s_processors(0);
