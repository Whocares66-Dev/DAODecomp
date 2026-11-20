namespace DirtySDK {
extern int g_memGroupDepth;
// FUNCTION: 0x0044C250
void DirtyMemGroupLeave() {
    if (g_memGroupDepth > 0) {
        --g_memGroupDepth;
    }
}
}
