#pragma once
#include "Gff4/FileHeader.h"

namespace Gff4
{
class StructReader;
class TemplateView;
class ImageView
{
  public:
    StructReader *GetRootStructReader(StructReader *out) const;                 // 0x004D5360
    TemplateView *GetTemplateView(TemplateView *out, unsigned int index) const; // 0x004D53A0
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
        return data && size > sizeof(FileHeader) && data->magic == 0x20464647 && data->version == 0x302e3456;
    }
    // The readers accept the one-past-end address but reject the header address.
    static bool ContainsAddress(const void *base, unsigned int length, const void *address)
    {
        return address <= static_cast<const char *>(base) + length && address > base;
    }

    FileHeader *data;  // +0x00
    unsigned int size; // +0x04
};
} // namespace Gff4
