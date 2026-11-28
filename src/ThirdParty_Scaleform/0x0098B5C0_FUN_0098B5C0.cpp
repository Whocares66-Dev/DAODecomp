#include <string.h>
struct Ref;
struct RefOps
{
    void(__fastcall *add)(Ref *);
    void(__fastcall *release)(Ref *, int);
};
struct Ref
{
    int unk0, unk4;
    RefOps *unk8;
};
unsigned __cdecl FUN_00985090(const unsigned short *);
void __fastcall FUN_0098AFE0(void *, void *, int, int, Ref **);
struct Unknown
{
    void FUN_0098AF20();
    void FUN_0098AFE0(int, int, Ref **);
};
class Buffer
{
  public:
    unsigned short *FUN_009898C0(unsigned, unsigned, unsigned);
    void FUN_0098B5C0(unsigned, const unsigned short *, unsigned, unsigned, Ref *);
    int pad[9];
    unsigned short unk24;
};
// Inserts wide characters and updates their associated reference.
// FUNCTION: 0x0098B5C0
void Buffer::FUN_0098B5C0(unsigned unused, const unsigned short *text, unsigned index, unsigned count, Ref *ref)
{
    if (count > 0)
    {
        if (count == (unsigned)-1)
            count = FUN_00985090(text);
        unsigned short *dst = FUN_009898C0(unused, index, count);
        if (dst)
        {
            memcpy(dst, text, count * 2);
            if (ref)
            {
                ref->unk8->add(ref);
                Ref *tmp = ref;
                ((Unknown *)((char *)this + 0x10))->FUN_0098AFE0(index, count, &tmp);
                ref->unk8->release(ref, 0);
            }
            ((Unknown *)this)->FUN_0098AF20();
            ++unk24;
        }
    }
}
