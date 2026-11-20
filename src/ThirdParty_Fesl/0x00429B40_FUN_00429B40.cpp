extern int* DAT_00C1D9E4;
extern int __cdecl FUN_00428870(int*);

// Stores the helper result in the global object at offset 0xAC.
// FUNCTION: 0x00429B40
void FUN_00429B40()
{
    int* object = DAT_00C1D9E4;
    int result = FUN_00428870(DAT_00C1D9E4);
    object[0xAC / 4] = result;
}
