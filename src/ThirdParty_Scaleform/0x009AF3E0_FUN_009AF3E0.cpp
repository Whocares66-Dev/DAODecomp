// Candidate for 0x009AF3E0 FUN_009AF3E0 (variant: compiler memory barrier between the store and the flag).

#include <intrin.h>

class Obj {
public:
    void Set(int v);
    char pad0[0x14];
    int m14;
    char pad1[0x5C];
    unsigned char m74;
};

// FUNCTION: 0x009AF3E0
void Obj::Set(int v)
{
    m14 = v;
    _ReadWriteBarrier();
    m74 |= 1;
}
