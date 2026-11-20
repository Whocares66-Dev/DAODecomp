struct GLock {
    void Lock();
    void Unlock();
};

struct ScaleformObject {
    int pad0[0x39];
    GLock lock;
    int padE8[8];
    int value;
    int GetValue();
};

// FUNCTION: 0x009178B0
int ScaleformObject::GetValue() {
    lock.Lock();
    int result = value;
    lock.Unlock();
    return result;
}
