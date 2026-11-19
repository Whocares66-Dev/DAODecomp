// Candidate for 0x004684B0 Renderer::MoviePlayerInternal::SetHidden.

namespace Multithreading {
class ScopedLock {
public:
    int unk0;
    int unk4;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
};
}

namespace Renderer {
class MoviePlayerInternal {
public:
    char pad0[8];
    int mutexData;
    char pad1[0x47 - 12];
    bool hidden;
    void SetHidden(bool suspended);
};
}

// FUNCTION: 0x004684B0
void Renderer::MoviePlayerInternal::SetHidden(bool suspended)
{
    Multithreading::ScopedLock lock(&mutexData, true);
    hidden = suspended;
}
