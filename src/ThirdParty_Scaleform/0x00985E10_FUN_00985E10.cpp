typedef void (__thiscall *RetainFunction)(void*);
typedef void (__fastcall *ReleaseFunction)(void*, int);
// Replaces the referenced object and increments the change counter.
// FUNCTION: 0x00985E10
void __fastcall FUN_00985E10(char* state, int, char* object)
{
    if (object)
        (*(RetainFunction**)(object + 8))[0](object);
    char* old = *(char**)(state + 12);
    if (old)
        (*(ReleaseFunction**)(old + 8))[1](old, 0);
    *(char* volatile*)(state + 12) = object;
    ++*(volatile unsigned short*)(state + 0x24);
}
