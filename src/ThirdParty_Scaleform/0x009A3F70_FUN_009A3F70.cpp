struct GASTextFormatCtorFunction
{
    void *vfunction13(int arg);
};

struct GFxTextParagraphFormat
{
    int unk0;
    unsigned int unk4;
    unsigned int unk8;
    int unkC;
    int unk10;
    GFxTextParagraphFormat(int arg) throw();
};

namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}
#include <new>

// FUNCTION: 0x009A3F70
void *GASTextFormatCtorFunction::vfunction13(int arg)
{
    GFxTextParagraphFormat *p = (GFxTextParagraphFormat *)GMemory::Alloc(0x88);
    if (p)
    {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        return new (p) GFxTextParagraphFormat(arg);
    }
    return 0;
}
