struct ECMemoryPoolTls {
    char pad0[0x88];
    unsigned int poolIdCount;
};

namespace ECMemory {
__declspec(thread) static ECMemoryPoolTls g_poolTls;

// FUNCTION: 0x004B8B60
void __cdecl PopPoolId(unsigned int id)
{
    if (id != 0xffffffff) {
        if (g_poolTls.poolIdCount > 0) {
            g_poolTls.poolIdCount = g_poolTls.poolIdCount - 1;
        }
    }
}

}
