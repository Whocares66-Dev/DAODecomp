class GLock {
public:
    int pad[5];
    void Lock();
    void Unlock();
};

class ScaleformObject {
public:
    int pad0[0x9fc / 4];
    GLock lock;
    int FUN_00975610(int a, int b, int c, int d, int e, int f);
    int FUN_00977660(int a, int b, int c, int d, int e, int f);
};

// Forwards six arguments to FUN_00975610 while holding the object's lock.
// FUNCTION: 0x00977660
int ScaleformObject::FUN_00977660(int a, int b, int c, int d, int e, int f) {
    lock.Lock();
    int result = FUN_00975610(a, b, c, d, e, f);
    lock.Unlock();
    return result;
}
