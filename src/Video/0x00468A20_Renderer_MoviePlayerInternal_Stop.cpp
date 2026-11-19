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
    char pad1[0x44 - 12];
    bool cropToFill;
    void Close();
    void Stop();
};
}

// FUNCTION: 0x00468A20
void Renderer::MoviePlayerInternal::Stop()
{
    {
        Multithreading::ScopedLock lock(&mutexData, true);
        Close();
    }
}
