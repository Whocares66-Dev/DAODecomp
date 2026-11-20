extern int* DAT_00C1D9E4;
extern int __cdecl FUN_00427DB0(int*);

// Stores the result of processing the global object at offset 0x94.
// FUNCTION: 0x00429B20
void FUN_00429B20()
{
    int* object = DAT_00C1D9E4;
    int result = FUN_00427DB0(DAT_00C1D9E4);
    object[0x94 / 4] = result;
}

