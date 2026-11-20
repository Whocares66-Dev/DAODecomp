struct GLock {
    void Lock();
    void Unlock();
};
struct ScaleformObject {
    int pad0[28];
    int unk70;
    int pad74[28];
    GLock lock;
    unsigned char FUN_0091A950(int a, int b, int c);
};
unsigned char FUN_0091A770(void* context, int a, int b, int c);

// Forwards the request to FUN_0091A770, locking around it when the state is below 2.
// FUNCTION: 0x0091A950
unsigned char ScaleformObject::FUN_0091A950(int a, int b, int c) {
    if (unk70 >= 2)
        return FUN_0091A770((char*)this + 0x114, a, b, c);
    lock.Lock();
    unsigned char result = FUN_0091A770((char*)this + 0x114, a, b, c);
    lock.Unlock();
    return result;
}
