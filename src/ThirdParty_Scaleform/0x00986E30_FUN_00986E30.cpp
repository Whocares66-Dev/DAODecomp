extern int FUN_009869D0(int*, int, int*, const int*);
const int DAT_00C3FB70 = 0;
// FUNCTION: 0x00986E30
int FUN_00986E30(int a, int b, int index, int key)
{
    int pair[2];
    pair[0] = a;
    pair[1] = b;
    int result = FUN_009869D0(&index, key, pair, &DAT_00C3FB70);
    if (result != -1)
        return index + result * 12;
    return 0;
}
