// Adds signed 16-bit words with end-around carry and returns the complemented sum.
// FUNCTION: 0x00420BC0
__int64 FUN_00420BC0(short* words, unsigned int count)
{
    __int64 sum = 0;
    short* p = words;
    count -= count & 1;
    for (; count != 0; count -= 2)
    {
        sum += *p++;
        if (sum & 0xffff0000)
            sum = (sum & 0xffff) + 1;
    }
    return ~(sum & 0xffff);
}


