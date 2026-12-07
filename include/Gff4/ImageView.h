#pragma once
#include "Gff4/FileHeader.h"

namespace Gff4
{

class StructReader;
class TemplateView;
class ImageView
{
  public:
    StructReader *GetRootStructReader(StructReader *out);
    TemplateView *GetTemplateView(TemplateView *out, unsigned int index);
    ImageView()
    {
    }
    ImageView(void *image, unsigned int length) : data(static_cast<FileHeader *>(image)), size(length)
    {
    }
    __forceinline bool IsValid() const
    {
        return data && size > 0x1c && data->magic == 0x20464647 && data->version == 0x302e3456;
    }
    FileHeader *data;
    unsigned int size;
};
} // namespace Gff4
