struct PoolTls {
    int pad0;
    unsigned ids[0x21];
    unsigned count;
};

__declspec(thread) PoolTls g_poolTls;

namespace ECMemory {

// FUNCTION: 0x004B8AF0
unsigned int __cdecl GetCurrentPoolId(void)
{
    if (g_poolTls.count > 0) {
        return g_poolTls.ids[g_poolTls.count];
    }
    return 0;
}

}
