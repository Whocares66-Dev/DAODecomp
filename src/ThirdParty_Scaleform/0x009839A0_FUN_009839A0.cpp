void __stdcall FUN_009835B0(int* first, int* second, int value, int flag);

// Returns the first pointer after forwarding both pointers and fixed flags.
// FUNCTION: 0x009839A0
int* __stdcall FUN_009839A0(int* first, int* second)
{
    FUN_009835B0(first, second, -1, 1);
    return first;
}
