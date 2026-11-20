int FUN_00986A70(int* a, int b, int* c, unsigned int d);
struct Pair { int first; int second; };
// Searches records using a local pair of input values.
// FUNCTION: 0x00986E80
int FUN_00986E80(int first, int second, int records, int fourth)
{
    Pair local = { first, second };
    int index = FUN_00986A70(&records, fourth, &local.first, 0x00C3FB71);
    if (index != -1)
        return (int)((char*)records + index * 12);
    return 0;
}
