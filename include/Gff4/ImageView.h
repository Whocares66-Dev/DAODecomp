#pragma once

namespace Gff4
{
struct ImageHeader
{
    unsigned int words[6];
    int dataBase;
};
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
    ImageView(void *image, unsigned int length) : data(static_cast<ImageHeader *>(image)), size(length)
    {
    }
    __forceinline bool IsValid() const
    {
        return data && size > 0x1c && data->words[0] == 0x20464647 && data->words[1] == 0x302e3456;
    }
    ImageHeader *data;
    unsigned int size;
};
} // namespace Gff4
