struct GLock { ~GLock(); };
struct GAllocator { virtual ~GAllocator() {} };
extern GLock DAT_00C1D980;
extern GAllocator DAT_00C1D430;
// FUNCTION: 0x00AD52E0
void FUN_00AD52E0() {
    DAT_00C1D980.~GLock();
    DAT_00C1D430.~GAllocator();
}
