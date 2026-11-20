// Scaleform: returns the object at +0x14 if the test FUN_0090B7F0 accepts it, else NULL; the object's lock at +0x4C is held around the test.

class GLock {
public:
    void Lock();
    void Unlock();
};

bool __fastcall FUN_0090B7F0(long* p);

struct GLockOwner {
    char pad0[0x14];
    long* held;
    char pad1[0x4c - 0x18];
    GLock lock;
};

// FUNCTION: 0x009173B0
long* __fastcall FUN_009173B0(GLockOwner* self)
{
    self->lock.Lock();
    if (self->held != 0) {
        if (FUN_0090B7F0(self->held)) {
            long* r = self->held;
            self->lock.Unlock();
            return r;
        }
    }
    self->lock.Unlock();
    return 0;
}
