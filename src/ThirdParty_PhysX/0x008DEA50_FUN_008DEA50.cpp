#include <stddef.h>
class TiXmlParsingData;
namespace NXU
{
class TiXmlDocument;
class TiXmlBase
{
  public:
    static bool StringEqual(const char *, const char *, bool, int);
};
} // namespace NXU
class TiXmlBase
{
  public:
    static const char *SkipWhiteSpace(const char *, int);
};
class TiXmlNode : public TiXmlBase
{
  public:
    char pad[16];
    TiXmlNode *parent;
    char pad2[24];
    NXU::TiXmlDocument *GetDocument();
    TiXmlNode *Identify(const char *, int);
};
namespace NXU
{
class TiXmlDocument
{
  public:
    void SetError(int, const char *, TiXmlParsingData *, int);
};
class TiXmlDeclaration : public TiXmlNode
{
  public:
    char pad3[12];
    TiXmlDeclaration();
};
class TiXmlComment : public TiXmlNode
{
  public:
    TiXmlComment();
};
class TiXmlUnknown : public TiXmlNode
{
  public:
    TiXmlUnknown();
};
class TiXmlText : public TiXmlNode
{
  public:
    bool cdata;
    char pad3[3];
    TiXmlText(const char *);
    void SetCDATA(bool b)
    {
        cdata = b;
    }
};
class TiXmlElement : public TiXmlNode
{
  public:
    char pad3[36];
    TiXmlElement(const char *);
};
} // namespace NXU
int __cdecl FUN_004B7120(unsigned char, int);
// Identifies the next XML node from its opening characters.
// FUNCTION: 0x008DEA50
TiXmlNode *TiXmlNode::Identify(const char *p, int encoding)
{
    TiXmlNode *returnNode = 0;
    p = SkipWhiteSpace(p, encoding);
    if (!p || !*p || *p != '<')
        return 0;
    NXU::TiXmlDocument *doc = GetDocument();
    p = SkipWhiteSpace(p, encoding);
    if (!p || !*p)
        return 0;
    if (NXU::TiXmlBase::StringEqual(p, "<?xml", true, encoding))
        returnNode = new NXU::TiXmlDeclaration();
    else if (NXU::TiXmlBase::StringEqual(p, "<!--", false, encoding))
        returnNode = new NXU::TiXmlComment();
    else if (NXU::TiXmlBase::StringEqual(p, "<![CDATA[", false, encoding))
    {
        NXU::TiXmlText *text = new NXU::TiXmlText("");
        text->SetCDATA(true);
        returnNode = text;
    }
    else if (NXU::TiXmlBase::StringEqual(p, "<!", false, encoding))
        returnNode = new NXU::TiXmlUnknown();
    else if (FUN_004B7120((unsigned char)*(p + 1), encoding) || *(p + 1) == '_')
        returnNode = new NXU::TiXmlElement("");
    else
        returnNode = new NXU::TiXmlUnknown();
    if (returnNode)
        returnNode->parent = this;
    else if (doc)
        doc->SetError(3, 0, 0, 0);
    return returnNode;
}
