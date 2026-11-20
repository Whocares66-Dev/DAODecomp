__declspec(noinline) int __stdcall FUN_0090E750(unsigned int value)
{
    if (value <= 0x7f) return 1;
    if (value <= 0x7ff) return 2;
    if (value <= 0xffff) return 3;
    if (value <= 0x1fffff) return 4;
    if (value <= 0x3ffffff) return 5;
    return value <= 0x7fffffff ? 6 : 0;
}
// Computes the encoded length of a UTF-16 string or bounded sequence.
// FUNCTION: 0x0090EBC0
int __stdcall FUN_0090EBC0(const unsigned short* text, int limit)
{
    int total=0; int index=0; if (limit != -1) { if (limit > 0) { do { if (!text[index]) return total; total += FUN_0090E750(text[index]); ++index; } while(index < limit); } return total; } while(text[index]) { total += FUN_0090E750(text[index]); ++index; } return total;
}
