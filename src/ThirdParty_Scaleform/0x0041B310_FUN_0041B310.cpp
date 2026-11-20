#include <stddef.h>

class GLock {
public:
    GLock(unsigned int spinCount);
};

class GStandardAllocator {
public:
    virtual ~GStandardAllocator();
    int pad04[0x140];
    int unk504;
    int unk508;
    int unk50C;
    int data510[16];
    GLock lock;
    void FUN_0041AAB0();
    // FUNCTION: 0x0041B310
    GStandardAllocator();
};

extern "C" void* __cdecl memset(void*, int, size_t);

GStandardAllocator::GStandardAllocator() : lock(400) {
    memset((char*)this + 0x510, 0, 0x40);
    FUN_0041AAB0();
    *(int*)((char*)this + 0x504) = 0;
    *(int*)((char*)this + 0x508) = 0;
}
