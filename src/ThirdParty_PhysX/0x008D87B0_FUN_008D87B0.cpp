#include <stddef.h>
#include <string.h>
void __cdecl operator delete(void *) throw();
namespace NXU
{
class MemoryWriteBuffer
{
  public:
    virtual void unused();
    unsigned int unk4;
    unsigned int unk8;
    char *unkC;
    MemoryWriteBuffer *FUN_008D87B0(const void *, unsigned int);
};
} // namespace NXU
// Appends bytes to the buffer, growing its allocation when necessary.
// FUNCTION: 0x008D87B0
NXU::MemoryWriteBuffer *NXU::MemoryWriteBuffer::FUN_008D87B0(const void *src, unsigned int size)
{
    if (unk4 + size > unk8)
    {
        unk8 = unk4 + size + 0x1000;
        char *p = (char *)::operator new(unk8);
        if (unkC)
        {
            memcpy(p, unkC, unk4);
            operator delete(unkC);
        }
        unkC = p;
    }
    memcpy(unkC + unk4, src, size);
    unk4 += size;
    return this;
}
