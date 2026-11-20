namespace DirtySDK {
extern int g_memGroupDepth;
extern int g_memGroupStack[];

// FUNCTION: 0x0044C270
int DirtyMemGroupQuery() {
    return g_memGroupStack[g_memGroupDepth];
}
}
