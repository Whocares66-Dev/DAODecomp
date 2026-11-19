namespace Multithreading {
class Mutex {
public:
    bool Lock(int timeout);
};
}

namespace ECResMan {
class ResMan {
public:
    bool Lock(char tryOnly);
private:
    int pad0[0x17];
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x004C5390
bool ECResMan::ResMan::Lock(char tryOnly) {
    return mutex.Lock(tryOnly ? 0 : -1) ? true : false;
}
