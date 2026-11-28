#include <stdio.h>
#include <stddef.h>
#include "TiXmlString.h" // verified class header (tools/adopt.py)
inline TiXmlString::~TiXmlString()
{
    if (rep_ != nullrep_)
        operator delete(rep_);
}
class TiXmlBase
{
  public:
    static void EncodeString(const TiXmlString &, TiXmlString *);
};
class TiXmlText : public TiXmlBase
{
  public:
    char pad0[0x20];
    TiXmlString value;
    char pad24[8];
    bool cdata;
    void Print(FILE *, int) const;
};
// Prints text as CDATA or as an encoded XML string.
// FUNCTION: 0x004B66B0
void TiXmlText::Print(FILE *cfile, int depth) const
{
    if (cdata)
    {
        fprintf(cfile, "\n");
        for (int i = 0; i < depth; ++i)
            fprintf(cfile, "    ");
        fprintf(cfile, "<![CDATA[%s]]>\n", value.start());
    }
    else
    {
        TiXmlString buffer;
        EncodeString(value, &buffer);
        fprintf(cfile, "%s", buffer.start());
    }
}
