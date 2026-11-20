// Forwards through a linked list and counts its nodes.
// FUNCTION: 0x0043FB10
int __fastcall FUN_0043FB10(int param_1)
{
    int count = 0;
    int* node = *(int**)(param_1 + 4);
    while (node != (int*)(param_1 + 4)) {
        ++count;
        node = (int*)*node;
    }
    return count;
}
