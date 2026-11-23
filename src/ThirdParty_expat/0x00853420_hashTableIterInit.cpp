// FUNCTION: 0x00853420
void __fastcall hashTableIterInit(unsigned* table, unsigned* iter)
{
    unsigned first = table[0];
    iter[0] = first;
    iter[1] = first + table[2] * 4;
}
