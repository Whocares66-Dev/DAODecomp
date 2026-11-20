class GLock {
public:
    int unk0, unk4;
    void* volatile unk8;
    int unkC, unk10;
    void Lock();
    void Unlock();
};

class FUN_00917850_Class {
public:
    int pad0[57];
    GLock lock;
    int padF8[3];
    int* entries;
    unsigned int count;
    bool Get(int* out, unsigned int index);
};

// Reads a two-word indexed entry while holding the object's lock.
// FUNCTION: 0x00917850
bool FUN_00917850_Class::Get(int* out, unsigned int index) {
    lock.Lock();
    if (index >= count) {
        lock.Unlock();
        return false;
    }
    int* entry = entries + index * 2;
    out[0] = entry[0];
    out[1] = entry[1];
    lock.Unlock();
    return true;
}
