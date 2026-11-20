typedef bool (__thiscall *CheckFn)(void*);
typedef void (__thiscall *ActionFn)(void*, int, int, void*);
typedef struct { void** vtable; } Interface;
// Checks the secondary interface and forwards a request through the containing object.
// FUNCTION: 0x0094F110
void FUN_0094F110(Interface* p, int value, int extra)
{
    char* object = p ? (char*)p - 0x14 : 0;
    char* secondary = object + 0x14;
    char* base = secondary ? secondary - 0x14 : 0;
    Interface* iface = (Interface*)(base + 0x14);
    if (((CheckFn)iface->vtable[1])(iface))
        ((ActionFn)((Interface*)object)->vtable[1])(object, 0x20, value, &extra);
}

