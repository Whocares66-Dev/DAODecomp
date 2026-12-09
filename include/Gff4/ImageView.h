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
    // 0x00A38EA0, among AnimClip's functions: the same test as IsValid, which the other units expand. Its callers
    // outside AnimClip.cpp see the body (ListTreeClips 0x0080ECF0 keeps the converted buffer in a register across
    // the call): they are IsValid's out-of-line copies, folded with this one by the linker.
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
