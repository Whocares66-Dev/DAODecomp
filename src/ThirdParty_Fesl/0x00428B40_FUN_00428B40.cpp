// Returns the field at offset 0xf4 from the object returned by slot 3.
// FUNCTION: 0x00428B40
int __fastcall FUN_00428B40(int* object)
{
    typedef int* (__thiscall *Method)(int*);
    return (((Method*)object[1])[3])(object + 1)[0x3d];
}
