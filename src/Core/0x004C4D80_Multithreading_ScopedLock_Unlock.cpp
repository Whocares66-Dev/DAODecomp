namespace Multithreading {

class Mutex {
public:
    bool Unlock();
};

class ScopedLock {
public:
    bool unk0;
    Mutex* mutex;
    bool Unlock();
};

}

// FUNCTION: 0x004C4D80
bool Multithreading::ScopedLock::Unlock()
{
    if (!unk0)
        return false;
    if (!mutex->Unlock())
        return false;
    unk0 = false;
    return true;
}
