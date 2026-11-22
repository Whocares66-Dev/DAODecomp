#include <windows.h>
#include <new>
// The SDK and VC8 intrinsics disagree on these two unused declarations.
#define _interlockedbittestandset adopt_interlockedbittestandset
#define _interlockedbittestandreset adopt_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "Multithreading/Mutex.h"
#include "Graphics/IMemoryFootprint.h"
// Keep the headers' private dependency sketches distinct.
#define std ListStd
#define SynchSafePointerListBase ListBaseDependency
#include "Multithreading/SynchSafePointerList.h"
#undef SynchSafePointerListBase
#undef std
class String;
// Supply operations used here but omitted from the resource header's string sketch.
#define capacity capacity; wstring& operator=(const String&); unsigned find(wchar_t, unsigned) const
#include "Resources.h"
#undef capacity
extern "C" void __cdecl _invalid_parameter_noinfo();
#define std ThreadStd
#define ECBase ThreadECBase
#include "Multithreading/ThreadManager.h"
#undef ECBase
#undef std
#define std PoolStd
#define ECBase PoolECBase
#define Mutex PoolMutex
#include "TexManager/TextureLoadTaskPool.h"
#undef Mutex
#undef ECBase
#undef std
#define std BaseStd
#define ECBase BaseECBase
#define Mutex BaseMutex
#include "Multithreading/SynchSafePointerListBase.h"
#undef Mutex
#undef ECBase
#undef std
#define Mutex TextureMutex
#define SynchSafePointerListBase TextureListBase
#define SynchSafePointerList TextureList
#define IMemoryFootprint TextureMemoryFootprint
#include "Graphics/Texture.h"
#undef IMemoryFootprint
#undef SynchSafePointerList
#undef SynchSafePointerListBase
#undef Mutex
#include "ResourceHandle.h"

class String { public: std::wstring ToLowerAscii(); };
namespace QueueABI {
// Owning handles add lifetime operations to the header's handle payload.
template<class T> class SynchSafePointer : public ::ResourceHandle {
public:
    SynchSafePointer(T* object);
    SynchSafePointer(const SynchSafePointer& other);
    ~SynchSafePointer() { Release(); }
    void Release();
};
class ResourceHandle : public SynchSafePointer<Graphics::Texture> {
public:
    ResourceHandle(Graphics::Texture* p) : SynchSafePointer<Graphics::Texture>(p) {}
    ResourceHandle(const ResourceHandle& p) : SynchSafePointer<Graphics::Texture>(p) {}
    ResourceHandle& operator=(const ResourceHandle& other);
};
class Texture : public Graphics::Texture {
public: void SetNativeTexture(Graphics::NativeTexture* value);
};
}
// The queue task contains eight bytes of task bookkeeping beyond Task's header.
class QueuedTextureLoad : public Multithreading::Task {
public:
    int bookkeeping[2];
    std::wstring name;
    QueueABI::ResourceHandle handle;
    int flag;
    int unk40;
    Resources res;
};

namespace stdext {
template<class K, class V> class hash_map {
public:
    int pad0[3];
    unsigned count;
    int pad10[14];
    V& operator[](const K& key);
};
}
class StringMap : public stdext::hash_map<std::wstring, void*> {};

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    int pad0[0x27];
    Graphics::NativeTexture* submitResource;
};



class PendingLoads : public StringMap {
public:
    void WaitAndClear();
    TextureLoadTaskPool pool;
    QueueABI::ResourceHandle QueueLoad(String* name, int flag, const Resources& resource);
};
}

// FUNCTION: 0x0084ACC0
QueueABI::ResourceHandle TexManager::PendingLoads::QueueLoad(String* name, int flag, const Resources& resource)
{
    Graphics::Texture* tex = 0;
    std::wstring lowered = name->ToLowerAscii();
    tex = new Graphics::Texture();
    if (tex == 0) {
        return QueueABI::ResourceHandle(0);
    }
    TexManager::TextureManager* tm = TexManager::TextureManager::Get();
    ((QueueABI::Texture*)tex)->SetNativeTexture(tm->submitResource);
    tex->ownsNative = false;
    QueueABI::ResourceHandle texture(tex);
    if (this->count >= 0x400) WaitAndClear();
    QueuedTextureLoad* task = (QueuedTextureLoad*)pool.AllocateTask();
    if (task != 0) {
        task->name = *name;
        if (task->name.find(L'.', 0) == -1) task->name.append(L".dds");
        task->handle = texture;
        task->flag = flag;
        task->res = resource;
        ((Multithreading::ThreadManager*)Multithreading::ThreadManager::Get())->QueueTask(task, 0);
        (*this)[lowered] = task;
    }
    return texture;
}


