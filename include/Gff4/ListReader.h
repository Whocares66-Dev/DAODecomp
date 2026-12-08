#pragma once
namespace ECBase
{
class ECString;
}
namespace Gff4
{
class GenericRef;
class StructReader;
class TemplateView;
class ListReader
{
  public:
    ListReader()
    {
    }
    ListReader(unsigned int listAddress, unsigned int imageAddress, unsigned int imageSize, unsigned int elementType)
        : listAddress(listAddress), imageAddress(imageAddress), imageSize(imageSize), elementType(elementType)
    {
    }
    unsigned int GetCount();
    GenericRef GetGenericRef(unsigned int index); // 0x004D5120
    TemplateView *GetElementTemplateView(TemplateView *out);
    StructReader GetStructElement(unsigned int index);
    int IsValid();
    ECBase::ECString GetElement(unsigned int index);
    union {
        unsigned int listAddress;
        unsigned int *first;
        int *elements;
        void *base;
    };
    union {
        unsigned int imageAddress;
        int fieldBase;
    };
    unsigned int imageSize;
    unsigned int elementType;
};

// The number of elements: the count word the list address points at (0 for no list).
__forceinline unsigned int ListCount(const ListReader &list)
{
    return list.first ? *list.first : 0;
}
} // namespace Gff4
