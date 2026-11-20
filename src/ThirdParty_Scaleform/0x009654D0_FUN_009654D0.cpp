// Returns the object at offset 0x1b8 when its virtual predicate succeeds.
// FUNCTION: 0x009654D0
int __fastcall FUN_009654D0(int* object)
{
    if (object[0x6e] && ((bool (__thiscall *)(int*))(*(int**)object)[0x26])(object))
        return object[0x6e];
    return 0;
}
