unsigned __stdcall FUN_0090F100(unsigned a, unsigned b, unsigned c);
class GFxSystemFontResourceKeyInterface { public: unsigned vfunction5(unsigned); };
// FUNCTION: 0x0095EB70
unsigned GFxSystemFontResourceKeyInterface::vfunction5(unsigned param_1)
{
    unsigned mask = **(unsigned**)(param_1 + 0x14) & 0x7fffffff;
    unsigned* p = *(unsigned**)(param_1 + 0x14);
    unsigned* q = p + 3;
    unsigned value = FUN_0090F100((unsigned)q, mask, 0x1505);
    unsigned x = *(unsigned*)(param_1 + 0x10);
    return (x >> 7) ^ *(unsigned*)(param_1 + 0x18) ^ x ^ value;
}
