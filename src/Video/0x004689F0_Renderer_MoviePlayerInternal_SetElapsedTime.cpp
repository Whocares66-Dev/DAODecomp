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
    char pad1[0x48 - 12];
    float elapsedTime;
    void SetElapsedTime(float seconds);
};
}

// FUNCTION: 0x004689F0
void Renderer::MoviePlayerInternal::SetElapsedTime(float seconds)
{
    Multithreading::ScopedLock lock(&mutexData, true);
    elapsedTime = seconds;
}
