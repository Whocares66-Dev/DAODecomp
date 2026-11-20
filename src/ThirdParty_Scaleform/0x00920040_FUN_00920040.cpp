typedef void (__fastcall *ReleaseReference)(void*, int);
typedef void (__thiscall *AddReference)(void*);
// Replaces a reference, releasing the old object and retaining the new one.
// FUNCTION: 0x00920040
void __fastcall FUN_00920040(void** self, void*, void** value)
{
    void** old = (void**)self[9];
    if (old)
        ((ReleaseReference*)((void**)old[2]))[1](old, 0);
    self[9] = value;
    if (value)
        ((AddReference*)((void**)value[2]))[0](value);
}
