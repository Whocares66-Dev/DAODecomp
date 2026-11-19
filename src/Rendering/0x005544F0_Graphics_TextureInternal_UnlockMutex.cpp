// Candidate for 0x005544F0 Graphics::TextureInternal::UnlockMutex. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Multithreading {
class Mutex {
public:
    bool Unlock();
};
}

namespace Graphics {
class TextureInternal {
public:
    char pad0[0x20];
    Multithreading::Mutex* mutex;
    void UnlockMutex();
};
}

// FUNCTION: 0x005544F0
void Graphics::TextureInternal::UnlockMutex() {
    mutex->Unlock();
}
