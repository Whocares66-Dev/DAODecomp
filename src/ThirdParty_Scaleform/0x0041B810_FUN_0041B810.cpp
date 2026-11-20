typedef void (__thiscall *AddRefFunction)(void*);
typedef void (__fastcall *ReleaseFunction)(void*, int);
extern void* DAT_00C1D9B8;

// Replaces the global object, retaining the new object and releasing the old one.
// FUNCTION: 0x0041B810
void FUN_0041B810(void* value)
{
    if (value)
        (*(AddRefFunction**)((char*)value + 8))[0](value);
    if (DAT_00C1D9B8)
        (*(ReleaseFunction**)((char*)DAT_00C1D9B8 + 8))[1](DAT_00C1D9B8, 0);
    DAT_00C1D9B8 = value;
}
