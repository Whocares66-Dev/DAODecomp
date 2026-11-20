// Candidate for 0x00AD52D0 FUN_00AD52D0. Check: python tools/daocheck.py <this file>

class GDebugAllocator {
public:
    virtual ~GDebugAllocator() {}
    virtual void Allocate();
};

extern GDebugAllocator DAT_00BF0DE8;

// FUNCTION: 0x00AD52D0
void FUN_00AD52D0()
{
    DAT_00BF0DE8.~GDebugAllocator();
}
