unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct HashData { unsigned a, b, c, d; };
__forceinline unsigned Hash(const unsigned char* data, unsigned i) { unsigned hash = 0x1505; do { --i; hash = hash * 0x1003f + data[i]; } while (i > 0); return hash; }
struct StringView { unsigned length; const unsigned char* text; };
__forceinline StringView View(const unsigned* p) { StringView v; v.length = *p & 0x7fffffff; v.text = (const unsigned char*)(p+3); return v; }
// Hashes a 16-byte value and two strings.
// FUNCTION: 0x009A0420
unsigned __fastcall FUN_009A0420(unsigned char* p)
{
    HashData data;
    data.a = *(unsigned*)(p + 0x48);
    data.b = *(unsigned*)(p + 0x4c);
    data.c = *(unsigned*)(p + 0x50);
    data.d = p[0x54];
    unsigned hash = Hash((unsigned char*)&data, 16);
    unsigned* a = *(unsigned**)(p + 0x40);
    StringView av = View(a);
    unsigned h = FUN_0090F100(av.text, av.length, 0x1505) ^ hash;
    unsigned* b = *(unsigned**)(p + 0x44);
    StringView bv = View(b);
    return FUN_0090F100(bv.text, bv.length, 0x1505) ^ h;
}





