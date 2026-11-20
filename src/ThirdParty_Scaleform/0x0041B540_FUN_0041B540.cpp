class GLock {
public:
    void Lock();
    void Unlock();
};

extern GLock DAT_00C1D9A0;

class GDebugAllocator {
public:
    void vfunction8();
};

// FUNCTION: 0x0041B540
void GDebugAllocator::vfunction8() {
    DAT_00C1D9A0.Lock();
    DAT_00C1D9A0.Unlock();
}
