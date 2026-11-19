// Candidate for 0x004C0050 EngineServices::EngineServices. Check: python tools/daocheck.py <this file>
#include <windows.h>

void NoOp();

class BuildVersion {
public:
    BuildVersion();
    unsigned char pad0[4];
};

class ECLog {
public:
    ECLog();
    unsigned char pad0[0x890];
};

namespace ECFileAccess {
class Aliases {
public:
    Aliases();
    void Clear();
    unsigned char pad0[4];
};
}

class RandomGenerator {
public:
    RandomGenerator();
    ~RandomGenerator();
    unsigned char pad0[0x98];
};

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    unsigned char pad0[0x20];
};
}

namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
}

class NameSlot {
public:
    unsigned char pad0[8];
    std::wstring text;
};

class EngineServices {
public:
    EngineServices();
    ~EngineServices();
    void InitPerformanceFrequency();
    BuildVersion* buildVersion;
    ECLog* log;
    RandomGenerator* random;
    unsigned char pad0C[4];
    LARGE_INTEGER performanceFrequency;
    ECFileAccess::Aliases* aliases;
    NameSlot* names[0x31];
    Multithreading::Mutex* mutex;
    unsigned char byteE4;
};

// FUNCTION: 0x004C0050
EngineServices::EngineServices()
{
    NoOp();
    byteE4 = 0;
    log = new ECLog();
    buildVersion = new BuildVersion();
    InitPerformanceFrequency();
    aliases = new ECFileAccess::Aliases();
    for (int i = 0; i < 0x31; ++i) {
        names[i] = 0;
    }
    random = new RandomGenerator();
    mutex = new Multithreading::Mutex(true, 0);
}
