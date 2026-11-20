struct KeyBits {
    unsigned sizeAndFlags; unsigned pad[2];
    __forceinline unsigned Size() const { return sizeAndFlags & 0x7fffffff; }
    __forceinline const char* Data() const { return (const char*)(this + 1); }
};
struct KeyData { int pad[4]; KeyBits* bits; unsigned x14, x18, x1c, x20, x24; };
unsigned __stdcall FUN_0090F0D0(const char* a, unsigned b, unsigned c);
class GFxMovieDataDefFileKeyInterface { public: unsigned vfunction5(KeyData* key); };
// FUNCTION: 0x00917A80
unsigned GFxMovieDataDefFileKeyInterface::vfunction5(KeyData* key)
{
    unsigned result = FUN_0090F0D0(key->bits->Data(), key->bits->Size(), 0x1505);
    unsigned value = key->x24 ^ key->x20 ^ key->x14;
    return (value >> 7) ^ key->x18 ^ value ^ result;
}
