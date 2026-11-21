#include <windows.h>

class String;
namespace std {
class wstring {
public:
    char pad0[28];
    wstring() {}
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wchar_t* s);
    wstring& operator=(const String& s);
    unsigned find(wchar_t c, unsigned pos) const;
    void append(const wchar_t* s);
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

namespace Graphics { class Texture; }

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(T* object);
    SynchSafePointer(const SynchSafePointer& other);
    ~SynchSafePointer() { Release(); }
    void Release();
    T* target;
    bool weak;
};
class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(class Task* waiter, class Task* task);
};
}

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    int pad[8];
};

class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced();
    int strongCount;
    int pad[2];
};

template <class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    ~SynchSafePointerList();
};
}

namespace Graphics {
class NativeTexture;
// Memory footprint interface.
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int*, int*) = 0;
};

class Texture : public Multithreading::SynchSafePointerList<Texture>, public IMemoryFootprint, public virtual Multithreading::SynchSafePointerListBase {
public:
    Texture();
    void SetNativeTexture(NativeTexture* value);
    virtual ~Texture();
    virtual void GetMemoryFootprint(int* first, int* second);
    virtual void CollectResourceFootprint(int arg);

    bool ownsNative;
    Graphics::NativeTexture* nativeTexture;
    void* overrideTexture;
    Multithreading::Mutex mutex14;
    int unk34[10];
};
}


class Resources {
public:
    Resources& operator=(const Resources& other);
    void* unk0;
};

class ResourceHandle : public Multithreading::SynchSafePointer<Graphics::Texture> {
public:
    ResourceHandle(Graphics::Texture* p) : Multithreading::SynchSafePointer<Graphics::Texture>(p) {}
    ResourceHandle(const ResourceHandle& p) : Multithreading::SynchSafePointer<Graphics::Texture>(p) {}
    ResourceHandle& operator=(const ResourceHandle& other);
};

namespace Multithreading {
class Task { public: int unk0[6]; };
}

class TextureLoadTask : public Multithreading::Task {
public:
    std::wstring name;
    ResourceHandle handle;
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

class TextureLoadTaskPool {
public:
    void* AllocateTask();
};

class PendingLoads : public StringMap {
public:
    void WaitAndClear();
    TextureLoadTaskPool pool;
    ResourceHandle QueueLoad(String* name, int flag, const Resources& resource);
};
}

// FUNCTION: 0x0084ACC0
ResourceHandle TexManager::PendingLoads::QueueLoad(String* name, int flag, const Resources& resource)
{
    Graphics::Texture* tex = 0;
    std::wstring lowered = name->ToLowerAscii();
    tex = new Graphics::Texture();
    if (tex == 0) {
        return ResourceHandle(0);
    }
    TexManager::TextureManager* tm = TexManager::TextureManager::Get();
    tex->SetNativeTexture(tm->submitResource);
    tex->ownsNative = false;
    ResourceHandle texture(tex);
    if (this->count >= 0x400) WaitAndClear();
    TextureLoadTask* task = (TextureLoadTask*)pool.AllocateTask();
    if (task != 0) {
        task->name = *name;
        if (task->name.find(L'.', 0) == -1) task->name.append(L".dds");
        task->handle = texture;
        task->flag = flag;
        task->res = resource;
        Multithreading::ThreadManager::Get()->QueueTask(task, 0);
        (*this)[lowered] = task;
    }
    return texture;
}

