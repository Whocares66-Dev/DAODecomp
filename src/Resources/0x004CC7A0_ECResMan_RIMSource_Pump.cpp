namespace Multithreading {
struct Task {
    virtual ~Task();
    virtual int RunInline();
    virtual int Execute(float unused);
};
}

namespace ECResMan {
struct ResourceSource {
    int pad0[0x68 / 4];
    bool closed;
    bool open;
    char pad2[2];
    bool Lock(bool block);
    bool Unlock();
};

struct RIMSource : ResourceSource {
    int pad1[(0xd0 - 0x6c) / 4];
    Multithreading::Task taskBase;
    static float s_infinity;
    int GetLoadPhase();
    void SetManagerState(int status);
    void Pump();
};
}

// FUNCTION: 0x004CC7A0
void ECResMan::RIMSource::Pump()
{
    if (!Lock(false)) {
        return;
    }
    int phase = GetLoadPhase();
    if (phase == 1) {
        taskBase.Execute(s_infinity);
        Unlock();
        return;
    }
    if (phase == 2) {
        SetManagerState(2);
    }
    Unlock();
}
