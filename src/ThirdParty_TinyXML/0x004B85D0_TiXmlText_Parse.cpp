#include <string.h>
#include "TiXmlString.h"      // verified class header (tools/adopt.py)
#include "TiXmlParsingData.h" // verified class header (tools/adopt.py)
inline TiXmlString::~TiXmlString()
{
    if (rep_ != nullrep_)
        ::operator delete(rep_);
}
typedef int TiXmlEncoding;
class TiXmlBase
{
  public:
    static const char *ReadText(const char *, TiXmlString *, bool, const char *, bool, TiXmlEncoding);
    char pad0[4];
    int locRow, locCol;
};
namespace NXU
{
class TiXmlBase
{
  public:
    static bool StringEqual(const char *, const char *, bool, TiXmlEncoding);
};
} // namespace NXU
class TiXmlDocument
{
  public:
    void SetError(int, const char *, TiXmlParsingData *, TiXmlEncoding);
};
class TiXmlNode : public TiXmlBase
{
  public:
    TiXmlDocument *GetDocument();
};
class TiXmlText : public TiXmlNode
{
  public:
    const char *Parse(const char *, TiXmlParsingData *, TiXmlEncoding);
    char pad1[0x14];
    TiXmlString value;
    char pad2[8];
    bool cdata;
};
// FUNCTION: 0x004B85D0
const char *TiXmlText::Parse(const char *p, TiXmlParsingData *data, TiXmlEncoding encoding)
{
    value.assign("", 0);
    TiXmlDocument *document = GetDocument();
    if (data != 0)
    {
        data->Stamp(p, encoding);
        locRow = data->cursor.row;
        locCol = data->cursor.col;
    }
    if (!cdata && !NXU::TiXmlBase::StringEqual(p, "<![CDATA[", false, encoding))
    {
        const char *r = ReadText(p, &value, true, "<", false, encoding);
        if (r != 0)
            return r - 1;
    }
    else
    {
        cdata = true;
        if (!NXU::TiXmlBase::StringEqual(p, "<![CDATA[", false, encoding))
        {
            document->SetError(0xf, p, data, encoding);
        }
        else
        {
            const char *tag = "<![CDATA[";
            p += strlen(tag);
            while (p != 0 && *p != 0 && !NXU::TiXmlBase::StringEqual(p, "]]>", false, encoding))
            {
                char c = *p;
                value.append(&c, 1);
                p++;
            }
            TiXmlString tmp;
            p = ReadText(p, &tmp, false, "]]>", false, encoding);
            return p;
        }
    }
    return 0;
}
