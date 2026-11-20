// FUNCTION: 0x009D7110
bool FUN_009D7110(unsigned short* a, unsigned short* b)
{
    return *a == *b ? a[1] < b[1] : *a < *b;
}
