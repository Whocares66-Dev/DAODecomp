// Candidate for 0x00468480 Renderer::MoviePlayerInternal::IsPlaying. Check: python tools/daocheck.py <this file>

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
    char pad1[0x45 - 12];
    bool playing;
    bool IsPlaying();
};
}

// FUNCTION: 0x00468480
bool Renderer::MoviePlayerInternal::IsPlaying()
{
    bool result;
    {
        Multithreading::ScopedLock lock(&mutexData, true);
        result = playing;
    }
    return result;
}
