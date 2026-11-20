// Scaleform paged-byte cursor: reads the next packed values from a PagedByteReader
// into this object's fields, then splits the flag word at +0x1c.

struct PagedByteDir
{
    char pad0[0xc];
    signed char** pages;
};

class PagedByteReader
{
public:
    PagedByteDir* dir;
    unsigned Read(unsigned idx, int* out);
};

// Stand-in for the caller's class: a PagedByteReader at +0, then the fields the function uses.
class PagedByteCursor : public PagedByteReader
{
public:
    unsigned pos;        // +0x04
    char pad8[0x8];      // +0x08
    int v10;             // +0x10
    int v14;             // +0x14
    int flag18;          // +0x18
    unsigned v1c;        // +0x1c
    unsigned v20;        // +0x20
    unsigned char b24;   // +0x24

    unsigned FUN_0095DEE0(unsigned idx, unsigned* out);
    void FUN_0095E000();
};

// FUNCTION: 0x0095E000
void PagedByteCursor::FUN_0095E000()
{
    if (flag18 != 0)
    {
        pos += Read(pos, &v10);
        pos += Read(pos, &v14);
        pos += FUN_0095DEE0(pos, &v1c);
        v20 = pos;
        b24 = 1;
        if (v1c & 1)
        {
            unsigned u = v1c >> 1;
            v20 = u;
            v20 += FUN_0095DEE0(u, &v1c);
            b24 = 0;
        }
        v1c = v1c >> 1;
    }
}
