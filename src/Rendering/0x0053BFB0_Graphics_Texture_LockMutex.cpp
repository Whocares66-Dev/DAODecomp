// Candidate for 0x0053BFB0 Graphics::Texture::LockMutex. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
};
}

namespace Graphics {
class Texture {
public:
    int pad0[5];
    Multithreading::Mutex mutex14;
    void LockMutex();
};
}

// FUNCTION: 0x0053BFB0
void Graphics::Texture::LockMutex()
{
    mutex14.Lock(-1);
}
