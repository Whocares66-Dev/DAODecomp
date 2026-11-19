namespace Multithreading {
class ScopedLock {
public:
    int unk0;
    int unk4;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

class EclipseGame {
public:
    void RequestExit(int exitCode);
    char pad0[0x90];
    char lockMutex[0x34];
    int exitCodeField;
    char pad2[0xcd - 0xc8];
    unsigned char unkCD;
};

// FUNCTION: 0x00401BD0
void EclipseGame::RequestExit(int exitCode)
{
    Multithreading::ScopedLock lock(&lockMutex, false);
    lock.Lock(-1);
    exitCodeField = exitCode;
    unkCD = 1;
}
