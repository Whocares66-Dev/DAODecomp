#include "TexManager/TextureLoadTask.h"

namespace SmartData
{
class Attribute
{
  public:
    int Get();
};
} // namespace SmartData

#include "Stub.h"

namespace TexManager
{
class TextureManager
{
  public:
    static TextureManager *Get();
    Multithreading::SynchSafePointer<Graphics::Texture> LoadTextureResource(
        const ECBase::ECString &name, Resources *res, Multithreading::SynchSafePointer<Graphics::Texture> *existing,
        int flag);
};
} // namespace TexManager

// From src/Rendering/0x0084A840_TexManager_TextureLoadTask_TextureLoadTask.cpp
// FUNCTION: 0x0084A840
TexManager::TextureLoadTask::TextureLoadTask() : Multithreading::Task(5), texture(0), done(false)
{
}

// From src/Rendering/0x0084A8C0_TexManager_TextureLoadTask_TextureLoadTask.cpp
// FUNCTION: 0x0084A8C0
TexManager::TextureLoadTask::~TextureLoadTask()
{
}

// From src/Rendering/0x0084A930_TexManager_TextureLoadTask_Execute.cpp
// FUNCTION: 0x0084A930
int TexManager::TextureLoadTask::Execute(float unused)
{
    if (res.State() == 1)
    {
        return 2;
    }
    if (res.State() == 2)
    {
        TexManager::TextureManager *tm = TexManager::TextureManager::Get();
        Multithreading::SynchSafePointer<Graphics::Texture> local = tm->LoadTextureResource(name, &res, 0, flag);
        if (local.target != 0)
        {
            local.Get()->ownsNative = false;
            texture.Get()->LockMutex();
            int v = ((SmartData::Attribute *)local.Get())->Get();
            ((Stub *)texture.Get())->SetDword_0xC(v);
            texture.Get()->ownsNative = true;
            texture.Get()->UnlockMutex();
        }
    }
    done = true;
    return 3;
}
