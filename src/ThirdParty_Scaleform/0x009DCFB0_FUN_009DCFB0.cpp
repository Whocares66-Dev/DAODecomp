// Clears bit 15 in each linked node until the embedded sentinel.
// FUNCTION: 0x009DCFB0
void __fastcall FUN_009DCFB0(void* param_1)
{
    int node = *(int*)((char*)param_1 + 0x30);
    char* sentinel = (char*)param_1 + 0x2c;
    while (node != (int)sentinel) {
        *(unsigned short*)(node + 0x20) &= 0x7fff;
        node = *(int*)(node + 4);
    }
}
