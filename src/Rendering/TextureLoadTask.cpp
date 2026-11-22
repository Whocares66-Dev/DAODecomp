// Texture.h supplies Mutex too; use that declaration for the task header dependency.
#pragma include_alias(<Multithreading/Mutex.h>, <Graphics/Texture.h>)
#include "Graphics/Texture.h"
#include "../../include/TexManager/TextureLoadTask.h"

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class Stub {
public:
    void* GetDword_0x0();
    void SetDword_0xC(int v);
};

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    Multithreading::SynchSafePointer LoadTextureResource(void* name, void* res, int zero, int unk);
};
}

// From src/Rendering/0x0084A840_TexManager_TextureLoadTask_TextureLoadTask.cpp
// FUNCTION: 0x0084A840
TexManager::TextureLoadTask::TextureLoadTask() : Multithreading::Task(5), sync((void*)0), flag40(false) {
}

// From src/Rendering/0x0084A8C0_TexManager_TextureLoadTask_TextureLoadTask.cpp
// FUNCTION: 0x0084A8C0
TexManager::TextureLoadTask::~TextureLoadTask() {
}

// From src/Rendering/0x0084A930_TexManager_TextureLoadTask_Execute.cpp
// FUNCTION: 0x0084A930
int TexManager::TextureLoadTask::Execute(float unused) {
    if (res.State() == 1) {
        return 2;
    }
    if (res.State() == 2) {
        TexManager::TextureManager* tm = TexManager::TextureManager::Get();
        Multithreading::SynchSafePointer local = tm->LoadTextureResource(&text, &res, 0, unk3C);
        if (local.target != 0) {
            Stub* s = (Stub*)((Stub*)&local)->GetDword_0x0();
            *((unsigned char*)s + 8) = 0;
            Graphics::Texture* t = (Graphics::Texture*)((Stub*)&sync)->GetDword_0x0();
            t->LockMutex();
            int v = ((SmartData::Attribute*)((Stub*)&local)->GetDword_0x0())->Get();
            ((Stub*)((Stub*)&sync)->GetDword_0x0())->SetDword_0xC(v);
            s = (Stub*)((Stub*)&sync)->GetDword_0x0();
            *((unsigned char*)s + 8) = 1;
            Multithreading::Mutex* m = (Multithreading::Mutex*)((Stub*)&sync)->GetDword_0x0();
            m->Unlock();
        }
    }
    flag40 = true;
    return 3;
}
