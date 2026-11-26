
namespace ECMemory {

void* Reallocate(void* ptr, unsigned int size);

struct PoolTls {
    int pad0;
    unsigned ids[0x21];
    unsigned count;
};

__declspec(thread) PoolTls g_poolTls;

namespace ECMemory {

// From src/Core/0x004136A0_ECMemory_ReallocateOrAllocate.cpp
// FUNCTION: 0x004136A0
void* __cdecl ReallocateOrAllocate(void* ptr, unsigned int size)
{
    if (ptr == 0) {
        return ::operator new(size);
    }
    return Reallocate(ptr, size);
}

}

// From src/Core/0x004B8AF0_ECMemory_GetCurrentPoolId.cpp
// FUNCTION: 0x004B8AF0
unsigned int __cdecl GetCurrentPoolId(void)
{
    if (g_poolTls.count > 0) {
        return g_poolTls.ids[g_poolTls.count];
    }
    return 0;
}

}
