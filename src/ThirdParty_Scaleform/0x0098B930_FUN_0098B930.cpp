// Candidate for 0x0098B930 FUN_0098B930. Check: python tools/daocheck.py <this file>
// Allocates a 0x28-byte block with GMemory and constructs the object in it from (param_1, this).

class GMemory {
public:
    static void* __stdcall Alloc(unsigned int size);
};

class GFxAllocOwner;

class GFxAllocated {
public:
    void* FUN_0098B550(int param_1, GFxAllocOwner* owner);
};

class GFxAllocOwner {
public:
    void* FUN_0098B930(int param_1);
};

// FUNCTION: 0x0098B930
void* GFxAllocOwner::FUN_0098B930(int param_1)
{
    void* mem = GMemory::Alloc(0x28);
    if (mem != 0) {
        return ((GFxAllocated*)mem)->FUN_0098B550(param_1, this);
    }
    return 0;
}
