#pragma once
namespace Gff4
{
class StructReader;
class ImageView;
class ListReader
{
  public:
    ListReader()
    {
    }
    ListReader(unsigned int a, unsigned int b, unsigned int c, unsigned int d) : unk0(a), unk4(b), unk8(c), unkC(d)
    {
    }
    unsigned int GetCount();
    StructReader GetStructReader(unsigned int index);
    ImageView *GetElementTemplateView(void *out);
    StructReader GetStructElement(unsigned int index);
    int IsValid();
    void *GetElement(void *out, unsigned int index);
    union {
        unsigned int unk0;
        unsigned int *first;
        int *elements;
        void *base;
    };
    union {
        unsigned int unk4;
        int fieldBase;
    };
    unsigned int unk8, unkC;
};
} // namespace Gff4
