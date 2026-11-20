// Candidate for 0x0041CA90 FUN_0041CA90. Check: python tools/daocheck.py <this file>
// Allocates a 0x28-byte GFILEFile with GMemory::Alloc, stamps its refcount-base magic words,
// then runs the GFILEFile constructor on it (3 stack arguments, ret 0xc); returns 0 if Alloc fails.

namespace GMemory {
    void* __stdcall Alloc(unsigned int size);
}

class GFILEFile {
public:
    static void* operator new(unsigned int size) {
        void* p = GMemory::Alloc(size);
        if (p != 0) {
            ((int*)p)[1] = 0x56471e89;
            ((int*)p)[2] = 0x9fe1234a;
        }
        return p;
    }
    GFILEFile(int a, int b, int c) throw();
    int pad[0xa];
};

// FUNCTION: 0x0041CA90
GFILEFile* FUN_0041CA90(int a, int b, int c)
{
    return new GFILEFile(a, b, c);
}
