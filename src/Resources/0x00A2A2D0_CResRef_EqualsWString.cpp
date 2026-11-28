#include <string.h>
// Candidate for 0x00A2A2D0 CResRef::EqualsWString. Check: python
// tools/daocheck.py <this file>

void operator delete(void *p) throw();
struct StrBuf
{
    int pad0;
    char data[16];
    int size;
    unsigned cap;
    __forceinline const void *c_str() const
    {
        return (cap >= 16) ? *(const void *const *)data : (const void *)data;
    }
    ~StrBuf() throw()
    {
        if (cap >= 16)
            operator delete(*(void **)data);
    }
};

class WStr
{
  public:
    char pad0[0x14];
    int len;
    void FUN_004C3AE0(void *out) throw();
};

class CResRef
{
  public:
    int pad0[8];
    char unk20;
    unsigned char unk21[0x20];
    __forceinline const void *Name() const
    {
        return unk21;
    }
    int EqualsWString(void *wstring);
};

// FUNCTION: 0x00A2A2D0
int CResRef::EqualsWString(void *wstring)
{
    StrBuf s;
    ((WStr *)wstring)->FUN_004C3AE0(&s);
    unsigned len = (unsigned)((WStr *)wstring)->len;
    unsigned n = (len + 1 > 0x20) ? 0x20 : len + 1;
    int r = memcmp(s.c_str(), Name(), n);
    return r == 0;
}
