struct GASStyleSheetObject
{
    int pad0;
    unsigned unk4;
    unsigned unk8;
    GASStyleSheetObject *GASStyleSheetObject_ctor(int value);
};
struct GASStyleSheetCtorFunction
{
    GASStyleSheetObject *vfunction13(int value);
};
namespace GMemory
{
void *__stdcall Alloc(unsigned int size);
}

// FUNCTION: 0x009AE560
GASStyleSheetObject *GASStyleSheetCtorFunction::vfunction13(int value)
{
    GASStyleSheetObject *p = (GASStyleSheetObject *)GMemory::Alloc(0x34);
    if (p)
    {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        return p->GASStyleSheetObject_ctor(value);
    }
    return 0;
}
