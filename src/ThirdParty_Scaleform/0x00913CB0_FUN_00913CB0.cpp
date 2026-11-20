typedef char (__thiscall *TestFn)(void*);
typedef void (__thiscall *InvokeFn)(void*, int, int, void*);
// Tests the secondary interface and forwards a command to the primary interface.
// FUNCTION: 0x00913CB0
void FUN_00913CB0(void* p, int value, int extra)
{
    char* object = p ? (char*)p - 0x14 : 0;
    char* secondary = object + 0x14;
    char* base = secondary ? secondary - 0x14 : 0;
    void* iface = base + 0x14;
    if ((*(TestFn**)iface)[1](iface))
        (*(InvokeFn**)object)[1](object, 0x21, value, &extra);
}
