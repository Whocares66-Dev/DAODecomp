namespace Multithreading {

class Mutex {
public:
    bool Lock(int timeout);
};

class ScopedLock {
public:
    char unk0;
    Mutex* mutex;
    bool Lock(int timeout);
};

}

// FUNCTION: 0x004C4D50
bool Multithreading::ScopedLock::Lock(int timeout)
{
    if (unk0 == 1)
        return true;
    bool r = mutex->Lock(0);
    if (!r)
        r = mutex->Lock(timeout);
    unk0 = r;
    return r;
}
