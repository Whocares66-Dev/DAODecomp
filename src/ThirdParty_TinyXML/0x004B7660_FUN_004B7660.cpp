#include <ctype.h>

struct TinyString
{
    unsigned length() const
    {
        return *(const unsigned *)this;
    }
    char operator[](unsigned i) const
    {
        return ((const char *)this)[i + 8];
    }
};

class TiXmlText
{
  public:
    int pad0[8];
    const TinyString *value;
    bool Blank() const;
};

// FUNCTION: 0x004B7660
bool TiXmlText::Blank() const
{
    for (unsigned i = 0; i < value->length(); i++)
    {
        char c = (*value)[i];
        if (!(isspace((unsigned char)c) || c == '\n' || c == '\r'))
            return false;
    }
    return true;
}
