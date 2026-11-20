class GDebugAllocator {
public:
    virtual void vfunction0();
    virtual int* vfunction1(int*);
    virtual void vfunction2();
    virtual int* vfunction3(int*, int, int, int, int);
};
extern GDebugAllocator* DAT_00C1D99C;
GDebugAllocator* FUN_004191C0();
int* FUN_0041B560(int*, int, int, int, int, int);

// Looks up an allocation record and forwards it with the supplied arguments.
// FUNCTION: 0x0041B620
int* GDebugAllocator::vfunction3(int* p, int a, int b, int c, int d)
{
    if (!DAT_00C1D99C)
        DAT_00C1D99C = FUN_004191C0();
    int* record = DAT_00C1D99C->vfunction1(p + 3);
    if (!record)
        return 0;
    return FUN_0041B560(record, (int)p, a, b, c, d);
}
