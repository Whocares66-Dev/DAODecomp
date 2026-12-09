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
    // 0x00A38EA0, an ordinary function among AnimClip's (its two callers there rely on the registers it leaves
    // alone). It is the same test as IsValid: the callers in other units behave as callers of that inline's
    // out-of-line copy do (ListTreeClips 0x0080ECF0), which the linker would have folded with this function.
    bool HasGff4Header() const;
    ImageView()
    {
    }
    ImageView(void *image, unsigned int length) : data(static_cast<FileHeader *>(image)), size(length)
    {
    }
    bool IsValid() const
    {
        return data && size > 0x1c && data->magic == 0x20464647 && data->version == 0x302e3456;
    }
    FileHeader *data;
    unsigned int size;
};
} // namespace Gff4
