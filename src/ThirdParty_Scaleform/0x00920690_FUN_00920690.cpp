// Candidate for 0x00920690 FUN_00920690. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GASObject {
public:
    virtual bool vfunction4(int, const void*);
};

// FUNCTION: 0x00920690
bool GASObject::vfunction4(int, const void* p2)
{
    return this == p2;
}
