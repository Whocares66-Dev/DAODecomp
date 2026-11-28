#include <string.h>
#include "TiXmlString.h" // verified class header (tools/adopt.py)

inline TiXmlString &TiXmlString::operator=(const char *str)
{
    return assign(str, (unsigned int)strlen(str));
}
struct TiXmlNode
{
    int pad[6];
    TiXmlString value;
    void SetValue(const char *str);
};
// Assigns the supplied text to the node's value.

class TiXmlAttribute
{
  public:
    void Print(void *cfile, int depth, void *str) const;
    void vfunction2(void *cfile, int depth);
};

// From src/ThirdParty_TinyXML/0x004B53B0_FUN_004B53B0.cpp
// FUNCTION: 0x004B53B0
void TiXmlNode::SetValue(const char *str)
{
    value = str;
}

// From src/ThirdParty_TinyXML/0x004B6AF0_FUN_004B6AF0.cpp
// FUNCTION: 0x004B6AF0
void TiXmlAttribute::vfunction2(void *cfile, int depth)
{
    Print(cfile, depth, 0);
}
