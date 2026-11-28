class ChunkedByteBuffer
{
  public:
    unsigned int size, count, unk08;
    unsigned char **chunks;
    void FUN_009D79A0(unsigned int);
    void Push(const unsigned char *);
    __forceinline void write(unsigned char v)
    {
        unsigned int i = size >> 12;
        if (i >= count)
            FUN_009D79A0(i);
        chunks[i][size & 4095] = v;
        ++size;
    }
};
// Packs four signed integers into a variable-length byte sequence.
// FUNCTION: 0x009D91E0
int __fastcall FUN_009D91E0(ChunkedByteBuffer **self, void *, int a, int b, int c, int d)
{
    int lo = a, hi = a;
    if (b < lo)
        lo = b;
    if (b > hi)
        hi = b;
    if (c < lo)
        lo = c;
    if (c > hi)
        hi = c;
    if (d < lo)
        lo = d;
    if (d > hi)
        hi = d;
    if (lo >= -16 && hi <= 15)
    {
        {
            unsigned char v = (unsigned char)(8 | (unsigned char)(a << 4));
            self[0]->write(v);
        }
        {
            unsigned char v = (unsigned char)((((unsigned char)(a >> 4) & 1) | (unsigned char)(b << 1)) & 63) |
                              (unsigned char)(c << 6);
            self[0]->write(v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 2) & 7) | (unsigned char)(d << 3));
            self[0]->write(v);
        }
        return 3;
    }
    if (lo >= -64 && hi <= 63)
    {
        {
            unsigned char v = (unsigned char)(9 | (unsigned char)(a << 4));
            self[0]->write(v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(a >> 4) & 7) | (unsigned char)(b << 3));
            self[0]->write(v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(b >> 5) & 3) | (unsigned char)(c << 2));
            self[0]->write(v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 6) & 1) | (unsigned char)(d << 1));
            self[0]->write(v);
        }
        return 4;
    }
    if (lo >= -256 && hi <= 255)
    {
        {
            unsigned char v = (unsigned char)(10 | (unsigned char)(a << 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(a >> 4) & 31) | (unsigned char)(b << 5));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(b >> 3) & 63) | (unsigned char)(c << 6));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 2) & 127) | (unsigned char)(d << 7));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 1));
            self[0]->Push(&v);
        }
        return 5;
    }
    if (lo >= -1024 && hi <= 1023)
    {
        {
            unsigned char v = (unsigned char)(11 | (unsigned char)(a << 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(a >> 4) & 127) | (unsigned char)(b << 7));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(b >> 1));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(b >> 9) & 3) | (unsigned char)(c << 2));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 6) & 31) | (unsigned char)(d << 5));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 3));
            self[0]->Push(&v);
        }
        return 6;
    }
    if (lo >= -4096 && hi <= 4095)
    {
        {
            unsigned char v = (unsigned char)(12 | (unsigned char)(a << 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(a >> 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(a >> 12) & 1) | (unsigned char)(b << 1));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(b >> 7) & 63) | (unsigned char)(c << 6));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(c >> 2));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 10) & 7) | (unsigned char)(d << 3));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 5));
            self[0]->Push(&v);
        }
        return 7;
    }
    if (lo >= -16384 && hi <= 16383)
    {
        {
            unsigned char v = (unsigned char)(13 | (unsigned char)(a << 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(a >> 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(a >> 12) & 7) | (unsigned char)(b << 3));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(b >> 5));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(b >> 13) & 3) | (unsigned char)(c << 2));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(c >> 6));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 14) & 1) | (unsigned char)(d << 1));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 7));
            self[0]->Push(&v);
        }
        return 8;
    }
    if (lo >= -65536 && hi <= 65535)
    {
        {
            unsigned char v = (unsigned char)(14 | (unsigned char)(a << 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(a >> 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(a >> 12) & 31) | (unsigned char)(b << 5));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(b >> 3));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(b >> 11) & 63) | (unsigned char)(c << 6));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(c >> 2));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 10) & 127) | (unsigned char)(d << 7));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 1));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 9));
            self[0]->Push(&v);
        }
        return 9;
    }
    {
        {
            unsigned char v = (unsigned char)(15 | (unsigned char)(a << 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(a >> 4));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(a >> 12) & 127) | (unsigned char)(b << 7));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(b >> 1));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(b >> 9));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(b >> 17) & 3) | (unsigned char)(c << 2));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(c >> 6));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)(((unsigned char)(c >> 14) & 31) | (unsigned char)(d << 5));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 3));
            self[0]->Push(&v);
        }
        {
            unsigned char v = (unsigned char)((unsigned char)(d >> 11));
            self[0]->Push(&v);
        }
        return 10;
    }
}
