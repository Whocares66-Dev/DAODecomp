#include "TiXmlString.h"      // verified class header (tools/adopt.py)
#include "TiXmlParsingData.h" // verified class header (tools/adopt.py)
class TiXmlString;
class TiXmlNode;
class TiXmlDocument;

namespace NXU
{
class TiXmlBase
{
  public:
    static char StringEqual(const char *p, const char *tag, bool ignoreCase, int encoding);
};
} // namespace NXU

class TiXmlBase
{
  public:
    virtual ~TiXmlBase();
    virtual void vf04() = 0;
    virtual const char *Parse(const char *text, void *prevData, int encoding) = 0;
    TiXmlCursor location;
    char pad0[0x18 - 0x0c];
    TiXmlNode *firstChild;
    static const char *SkipWhiteSpace(const char *p, int encoding);
};

class TiXmlNode : public TiXmlBase
{
  public:
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void *vf34();
    virtual void vf38();
    virtual void vf3C() = 0;
    virtual void Accept() = 0;
    TiXmlNode *LinkEndChild(TiXmlNode *node);
};

class TiXmlDocument : public TiXmlNode
{
  public:
    char pad0[0x2c - sizeof(TiXmlNode)];
    bool error;
    int errorId;
    TiXmlString errorDesc;
    int unk38;
    TiXmlCursor errorLocation;
    bool unk44;
    virtual ~TiXmlDocument() throw();
    virtual void vf04();
    virtual const char *Parse(const char *text, void *prevData, int encoding);
    virtual void vf0C();
    virtual void vf10();
    virtual void vf3C();
    virtual void Accept();
    void SetError(int err, const char *loc, TiXmlParsingData *data, int enc);
    TiXmlNode *FUN_004B78E0(const char *p, int enc);
};

// FUNCTION: 0x004B7EF0
const char *TiXmlDocument::Parse(const char *text, void *prevData, int encoding)
{
    error = false;
    errorId = 0;
    errorDesc.assign("", 0);
    errorLocation.col = 0;
    errorLocation.row = 0;
    if (text == 0 || *text == 0)
    {
        SetError(13, 0, 0, 0);
        return 0;
    }
    location.col = -1;
    location.row = -1;
    if (prevData != 0)
    {
        location.row = ((int *)prevData)[0];
        location.col = ((int *)prevData)[1];
    }
    else
    {
        location.row = 0;
        location.col = 0;
    }
    TiXmlParsingData data;
    data.stamp = text;
    data.cursor.row = location.row;
    data.tabsize = unk38;
    data.cursor.col = location.col;
    location = data.cursor;
    TiXmlParsingData *cur = &data;
    if (encoding == 0 && text[0] != 0 && text[0] == (char)0xEF && text[1] != 0 && text[1] == (char)0xBB &&
        text[2] != 0 && text[2] == (char)0xBF)
    {
        encoding = 1;
        unk44 = true;
    }
    const char *p = TiXmlBase::SkipWhiteSpace(text, encoding);
    if (p == 0)
    {
        SetError(13, 0, 0, 0);
        return 0;
    }
    else
    {
        do
        {
            if (*p == 0)
                break;
            TiXmlNode *node = FUN_004B78E0(p, encoding);
            if (node == 0)
                break;
            p = node->Parse(p, cur, encoding);
            LinkEndChild(node);
            if (encoding == 0)
            {
                void *d = node->vf34();
                if (d != 0)
                {
                    d = node->vf34();
                    char *pc = (char *)(*(int *)((char *)d + 0x30) + 8);
                    if (*pc == 0)
                    {
                        encoding = 1;
                    }
                    else if (NXU::TiXmlBase::StringEqual(pc, "UTF-8", true, 0))
                    {
                        encoding = 1;
                    }
                    else
                    {
                        char c = NXU::TiXmlBase::StringEqual(pc, "UTF8", true, 0);
                        encoding = c ? 1 : 2;
                    }
                }
            }
            p = TiXmlBase::SkipWhiteSpace(p, encoding);
        } while (p != 0);
        if (firstChild == 0)
        {
            SetError(13, 0, 0, encoding);
            return 0;
        }
        return p;
    }
    SetError(13, 0, 0, encoding);
    return 0;
}
