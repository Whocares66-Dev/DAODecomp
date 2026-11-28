#include <string.h>
#include "Gff4/TemplateView.h"
#include "Gff4/Template.h" // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std
{
template <> class vector<unsigned char, allocator<unsigned char> >
{
    typedef unsigned char T;

  public:
    void *_Myfirstiter;
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;

    void _Tidy(bool wipe);
    void resize(unsigned int n, T val);

    unsigned int size() const
    {
        return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst);
    }
    bool empty() const
    {
        return size() == 0;
    }
    T *begin_ptr() const
    {
        T *first = _Myfirst;
        if (first != 0 && _Mylast - first != 0)
        {
            T *last = _Mylast;
            if (first > last)
            {
                _invalid_parameter_noinfo();
            }
            if (first >= _Mylast)
            {
                _invalid_parameter_noinfo();
            }
            return first;
        }
        else
            return 0;
    }
};
} // namespace std

namespace Gff4
{

void __cdecl SwapImageEndian(void *image, unsigned int size);

class File
{
  public:
    unsigned int unk00;
    unsigned int unk04;
    unsigned int platform;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int templateCount;
    unsigned int dataOffset;
    std::vector<Template> templates;
    std::vector<unsigned char> data;
    unsigned int alignment;
    char pad40[0x30];
    std::vector<unsigned char> image;

    void *GetTemplateView(void *out, unsigned int index);
    void BuildImage(unsigned int platform, unsigned char **outData, int *outSize);
};

} // namespace Gff4

// FUNCTION: 0x00A2BF50
void Gff4::File::BuildImage(unsigned int platform, unsigned char **outData, int *outSize)
{
    union {
        unsigned char bytes[2];
        unsigned short val;
    } endianTest;
    endianTest.bytes[0] = 1;
    endianTest.bytes[1] = 0;
    bool hostLittleEndian = (endianTest.val == 1);
    bool targetLittleEndian;
    switch (platform)
    {
    case 0x20204350:
        targetLittleEndian = true;
        break;
    case 0x20335350:
    case 0x30363358:
        targetLittleEndian = false;
        break;
    default:
        targetLittleEndian = hostLittleEndian;
        break;
    }
    bool needSwap = (hostLittleEndian != targetLittleEndian);

    image._Tidy(false);

    unsigned int numTemplates = (unsigned int)templates.size();
    int totalFields = 0;
    for (unsigned int i = 0; i < numTemplates; ++i)
    {
        TemplateView view;
        totalFields += ((TemplateView *)GetTemplateView(&view, i))->GetFieldCount();
    }

    unsigned int headerSize = numTemplates * 0x10 + 0x1c + totalFields * 0xc;
    unsigned int alignPad = (alignment - headerSize % alignment) % alignment;
    unsigned int alignedHeaderSize = alignPad + headerSize;

    image.resize(data.size() + alignPad + headerSize, 0xff);
    unsigned char *imgPtr = image.begin_ptr();

    this->templateCount = (unsigned int)templates.size();
    this->dataOffset = alignedHeaderSize;
    this->platform = platform;
    memcpy(imgPtr, this, 7 * 4);

    struct RawTemplate
    {
        unsigned int a, b, c, d;
    };
    struct RawField
    {
        unsigned int a, b, c;
    };
    RawTemplate *tmplOut = (RawTemplate *)(imgPtr + 0x1c);
    RawField *fieldOut = (RawField *)(imgPtr + 0x1c + numTemplates * 0x10);
    for (unsigned int i = 0; i < numTemplates; ++i)
    {
        TemplateView view;
        GetTemplateView(&view, i);
        *tmplOut = *(RawTemplate *)view.record;
        tmplOut->c = (unsigned int)((unsigned char *)fieldOut - imgPtr);
        unsigned int fc = (unsigned int)view.GetFieldCount();
        for (unsigned int j = 0; j < fc; ++j)
        {
            *fieldOut = *(RawField *)view.GetFieldByIndex((int)j);
            ++fieldOut;
        }
        ++tmplOut;
    }

    unsigned int dataSize = (unsigned int)data.size();
    memcpy(imgPtr + alignedHeaderSize, data.begin_ptr(), dataSize);

    if (needSwap)
    {
        unsigned int imageSize = (unsigned int)image.size();
        SwapImageEndian(image.begin_ptr(), imageSize);
    }

    *outData = image.begin_ptr();
    *outSize = (int)image.size();
}
