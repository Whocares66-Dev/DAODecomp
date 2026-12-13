#pragma once
#include "Gff4/StructReader.h"

namespace Gff4
{
class ListReader
{
  public:
    ListReader()
    {
    }
    ListReader(char *base, FileHeader *image, unsigned int imageSize, unsigned int elementType)
        : base(base), image(image), imageSize(imageSize), elementType(elementType)
    {
    }
    unsigned int GetCount();
    GenericRef GetGenericRef(unsigned int index); // 0x004D5120
    TemplateView *GetElementTemplateView(TemplateView *out);
    StructReader GetStructElement(unsigned int index);
    char *base;        // +0x00: count followed by serialized list elements
    FileHeader *image; // the GFF image, as StructReader::image
    unsigned int imageSize;
    unsigned int elementType;
};

// The number of elements: the count word the list address points at (0 for no list).
__forceinline unsigned int ListCount(const ListReader &list)
{
    return list.base ? StructReader::ListPointer::ReadCount(list.base, 0) : 0;
}
} // namespace Gff4
