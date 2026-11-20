class GLock {
public:
    void Lock();
    void Unlock();
};

class GArrayHolder {
public:
    int pad0[16];
    unsigned* entries;
    unsigned count;
    int pad1;
    GLock lock;

    unsigned Get(unsigned index);
};

// FUNCTION: 0x00917DA0
unsigned GArrayHolder::Get(unsigned index)
{
    lock.Lock();
    if (!(index < count)) {
        lock.Unlock();
        return 0;
    }
    unsigned value = entries[index];
    lock.Unlock();
    return value;
}

