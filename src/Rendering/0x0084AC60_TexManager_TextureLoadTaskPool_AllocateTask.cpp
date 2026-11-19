#include <new>

class TextureLoadTask {
public:
    TextureLoadTask();
    ~TextureLoadTask();
};

namespace TexManager {
class TextureLoadTaskPool {
public:
    TextureLoadTask* Alloc();
    void* AllocateTask();
};
}

// FUNCTION: 0x0084AC60
void* TexManager::TextureLoadTaskPool::AllocateTask()
{
    TextureLoadTask* t = Alloc();
    if (t) {
        new (t) TextureLoadTask();
    }
    return t;
}
