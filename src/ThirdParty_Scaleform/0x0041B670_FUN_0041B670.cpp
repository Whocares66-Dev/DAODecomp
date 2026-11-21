class GLock { public: void Lock(); void Unlock(); };

class GDebugAllocator { public: virtual void vfunction0(); virtual int* vfunction1(int); virtual void vfunction2(void*); virtual int* vfunction3(void*, int); virtual int* vfunction4(int*, int, int, int, int, int); };
class Unknown { public: void FUN_0041B280(int*, int); };
extern GDebugAllocator* DAT_00C1D99C;
extern Unknown* DAT_00C1D998;
extern GLock DAT_00C1D9A0;
GDebugAllocator* FUN_004191C0();
int* FUN_0041B560(int*, int, int, int, int, int);
int* FUN_0041B5C0(int, int*, int, int, int, int, int);
// Reallocates a debug allocation, allocating or freeing when either input is zero.
// FUNCTION: 0x0041B670
int* GDebugAllocator::vfunction4(int* p, int size, int a, int b, int c, int d) {
    if (!DAT_00C1D99C) DAT_00C1D99C = FUN_004191C0();
    if (!p) { int* result = DAT_00C1D99C->vfunction1(size + 12); return FUN_0041B560(result, size, a, b, c, d); }
    if (!size) {
        int* base = p - 2;
        DAT_00C1D9A0.Lock();
        if (DAT_00C1D998) DAT_00C1D998->FUN_0041B280(base, a);
        DAT_00C1D9A0.Unlock();
        DAT_00C1D99C->vfunction2(base);
        return 0;
    }
    int old = p[-2];
    int* result = DAT_00C1D99C->vfunction3(p - 2, size + 12);
    if (!result) return 0;
    return FUN_0041B5C0(old, result, size, a, b, c, d);
}


