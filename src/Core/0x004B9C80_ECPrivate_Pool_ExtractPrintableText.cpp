#include <stddef.h>

void *__cdecl memcpy(void *dst, const void *src, size_t count);

namespace ECPrivate
{
class Block
{
  public:
    static unsigned int __stdcall GetFooterTag(void *block);
};

class Pool
{
  public:
    virtual ~Pool();
    virtual bool FormatArena();
    virtual void Reset();
    virtual void WalkBlocks();
    virtual void *Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift);
    virtual void *Reallocate(void *ptr, unsigned int newSize);
    virtual void Free(void *ptr);
    virtual void *TakeFreeBlock(int size);
    virtual void DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3);
    virtual void AddFreeBlock(void *block);
    virtual void RemoveFreeBlock(void *block);
    virtual unsigned int GetLargestFreeBlock();
    virtual float GetFragmentation();
    virtual unsigned int GetUsedBytes();
    virtual unsigned int GetFreeBytes();
    virtual bool ContainsAddress(void *ptr);
    virtual void vf40();
    virtual void AccumulateUsedByTag(unsigned int *totals);
    virtual bool SetSubPoolGranule(unsigned int size);
    virtual int CreateSubPool(int a, int b, int c, int d);
    virtual void DestroySubPool(unsigned int id);
    unsigned int freeLists[20];
    wchar_t name[64];
    int id;
    void *arena;
    void *firstBlock;
    unsigned int arenaSize;
    unsigned int usableSize;
    unsigned int alignShift;
    unsigned int granule;
    int unkF0;
    unsigned int unkF4;
    int unkF8;
    unsigned char unkFC;
    unsigned char unkFD;
    char pad1[2];

    static bool __stdcall ExtractPrintableText(void *block, void *out, int maxChars);
};
} // namespace ECPrivate

// FUNCTION: 0x004B9C80
bool __stdcall ECPrivate::Pool::ExtractPrintableText(void *block, void *out, int maxChars)
{
    int remain = ECPrivate::Block::GetFooterTag(block);
    int room = maxChars - 1;
    unsigned short *src = (unsigned short *)((char *)block + 0x10);
    unsigned short *dst = (unsigned short *)out;
    unsigned short *start = src;
    bool first = true;
    bool wrote = false;

    int n = 0;
    while (remain > 0)
    {

        if (room <= 0)
            break;
        if (*src >= 0x21)
        {
            do
            {
                if (*src > 0x7e || remain <= 0)
                    break;
                src++;
                n++;
                remain -= 2;
            } while (*src >= 0x21);
            if (n >= 3)
            {
                if (!first)
                {
                    *dst++ = 0x20;
                    room--;
                }
                if (room > 0)
                {
                    if (n >= room)
                        n = room;
                    memcpy(dst, start, n * 2);
                    room -= n;
                    dst += n;
                    first = false;
                    wrote = true;
                }
            }
        }
        n = 0;
        while ((*src < 0x21 || *src > 0x7e) && remain > 0 && room > 0)
        {
            src = (unsigned short *)((char *)src + 1);
            remain--;
        }
        start = src;
    }
    *dst = 0;
    return wrote;
}
