namespace DirtySDK {
extern int g_memGroupDepth;
extern int g_memGroupStack[16];

// FUNCTION: 0x0044C230
void DirtyMemGroupEnter(int group)
{
    if (g_memGroupDepth < 0x10) {
        g_memGroupDepth = g_memGroupDepth + 1;
        g_memGroupStack[g_memGroupDepth] = group;
    }
}
}
