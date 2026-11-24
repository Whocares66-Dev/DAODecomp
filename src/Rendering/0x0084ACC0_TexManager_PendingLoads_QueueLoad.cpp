#include "TexManager/PendingLoads.h"
#include "Multithreading/ThreadManager.h"
#include "Stub.h"

// The library names this ECBase::ECString::ToLowerAscii() const (0x004C3970): ECString.h does not declare it yet.
class String : public ECBase::ECString {
public:
    ECBase::ECString ToLowerAscii();
};

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    int pad0[0x27];
    void* submitResource;  // +0x9C
};
}

// Out of line in the exe (0x0084A670).
template<> TexManager::TextureLoadTask*& stdext::hash_map<ECBase::ECString, TexManager::TextureLoadTask*>::operator[](const ECBase::ECString&);

// FUNCTION: 0x0084ACC0
Multithreading::SynchSafePointer<Graphics::Texture> TexManager::PendingLoads::QueueLoad(ECBase::ECString* name, int flag, const Resources& resource)
{
    Graphics::Texture* tex = 0;
    ECBase::ECString lowered = ((String*)name)->ToLowerAscii();
    tex = new Graphics::Texture();
    if (tex == 0) {
        return Multithreading::SynchSafePointer<Graphics::Texture>(0);
    }
    TexManager::TextureManager* tm = TexManager::TextureManager::Get();
    ((Stub*)tex)->SetDword_0xC(tm->submitResource);
    tex->ownsNative = false;
    Multithreading::SynchSafePointer<Graphics::Texture> texture(tex);
    if (map.size() >= 0x400) WaitAndClear();
    TextureLoadTask* task = pool.AllocateTask();
    if (task != 0) {
        task->name = *name;
        if (task->name.find(L'.', 0) == -1) task->name.append(L".dds");
        task->texture = texture;
        task->flag = flag;
        task->res = resource;
        Multithreading::ThreadManager::Get()->QueueTask(task, 0);
        map[lowered] = task;
    }
    return texture;
}
