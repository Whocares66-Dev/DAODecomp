namespace Multithreading {
class Mutex {
public:
    int pad0[8];
    Mutex(bool recursive, int unused);
    bool Lock(int timeout);
};
}

namespace Graphics {
class TextureInternal {
public:
    int pad0[8];
    Multithreading::Mutex* mutex;
    void LockMutex();
};
}

// FUNCTION: 0x00554470
void Graphics::TextureInternal::LockMutex() {
    if (mutex == 0) {
        mutex = new Multithreading::Mutex(true, 0);
    }
    mutex->Lock(-1);
}
