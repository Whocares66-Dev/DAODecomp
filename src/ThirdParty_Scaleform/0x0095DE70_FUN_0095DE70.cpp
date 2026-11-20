// Reads a 1- or 2-byte packed value from a paged byte table: the page for idx>>12 is
// looked up through this->dir->pages, the byte at idx&0xfff is sign-extended.
// Returns the number of bytes used (1 or 2), storing the value in *out.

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

// FUNCTION: 0x0095DE70
unsigned PagedByteReader::Read(unsigned idx, int* out)
{
    int v = (signed char)dir->pages[idx >> 12][idx & 0xfff];
    if (!(v & 1))
    {
        *out = v >> 1;
        return 1;
    }
    unsigned n = idx + 1;
    *out = ((int)(signed char)dir->pages[n >> 12][n & 0xfff] << 7) | ((v >> 1) & 0x7f);
    return 2;
}
