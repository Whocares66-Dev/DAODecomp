#include "gfx/GMemory.h"
struct Tag
{
    unsigned low : 1;
    unsigned high : 1;
};
template <class T> class TextStyleParserHandler
{
  public:
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3(int *value);
};
// FUNCTION: 0x009AB890 TextStyleParserHandler<char>::vfunction3
template <> void TextStyleParserHandler<char>::vfunction3(int *value)
{
    unsigned bits = (unsigned)value[2];
    unsigned tag = bits >> 30;
    value[1] = 0;
    if (tag)
    {
        if (((unsigned char)(tag >> 1) & 1))
        {
            if ((bits & 0x3fffffff) > 0)
                return;
        }
        if (tag & 1)
            return;
    }
    value[2] = bits & 0xc0000000;
    if (value[0])
        GMemory::Free((void *)value[0]);
    value[0] = 0;
}
