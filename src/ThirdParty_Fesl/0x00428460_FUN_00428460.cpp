typedef int* (__thiscall *GetObject)(void*);
// Returns the field at offset 0xe0 from the object obtained through the interface.
// FUNCTION: 0x00428460
int __fastcall FUN_00428460(int* self)
{
    return ((GetObject)(*(int**)(self + 1))[3])(self + 1)[0x38];
}
