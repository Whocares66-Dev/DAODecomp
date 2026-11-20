#include <intrin.h>
struct File {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual int f38(int, int);
};
// Seeks the wrapped file to the current buffered position and resets the buffer.
// FUNCTION: 0x00915D30
void __fastcall FUN_00915D30(int* p) {
    int offset = p[12] - p[11];
    File* file = (File*)p[4];
    _ReadWriteBarrier();
    offset += p[10];
    int pos = file->f38(offset, 0);
    if (pos != -1) { p[10] = 0; p[12] = pos; p[11] = 0; }
}


