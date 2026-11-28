#pragma once

namespace Gff4
{
struct ImageHeader
{
    unsigned int words[6];
    int dataBase;
};
class StructReader;
class ImageView
{
  public:
    void *GetRootStructReader(void *out);
    void *GetTemplateView(void *out, unsigned int index);
    StructReader GetRootStructReader();
    ImageView()
    {
    }
    ImageView(void *image, unsigned int length) : data(image), size(length)
    {
    }
    __forceinline bool IsValid() const
    {
        const unsigned int *words = static_cast<const unsigned int *>(data);
        return words && size > 0x1c && words[0] == 0x20464647 && words[1] == 0x302e3456;
    }
    union {
        void *data;
        unsigned int unk0;
    };
    union {
        unsigned int size;
        unsigned int unk4;
    };
};
} // namespace Gff4
