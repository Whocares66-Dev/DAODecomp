typedef int (__thiscall *Method)(void*);
extern void* __cdecl FUN_00A101C0(int);

// Calls slot 0x20 on the object returned by the lookup, or returns -1.
// FUNCTION: 0x00A10230
int __cdecl FUN_00A10230(int value)
{
    void* object = FUN_00A101C0(value);
    if (object)
        return (*(Method**)object)[8](object);
    return -1;
}
