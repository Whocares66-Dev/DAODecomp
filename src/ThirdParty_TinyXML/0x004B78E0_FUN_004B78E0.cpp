#include <stddef.h>
class TiXmlParsingData;
class TiXmlDocument;
class TiXmlBase
{
  public:
    static const char *SkipWhiteSpace(const char *, int);
};
namespace NXU
{
class TiXmlBase
{
  public:
    static bool StringEqual(const char *, const char *, bool, int);
};
} // namespace NXU
class TiXmlNode : public TiXmlBase
{
  public:
    char pad[16];
    TiXmlNode *parent;
    char pad2[24];
    TiXmlDocument *GetDocument();
    TiXmlNode *Identify(const char *, int);
};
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
int __cdecl FUN_004B7120(unsigned char, int);
// Identifies the next XML node from its opening characters.
// FUNCTION: 0x004B78E0
TiXmlNode *TiXmlNode::Identify(const char *p, int encoding)
{
    TiXmlNode *returnNode = 0;
    p = SkipWhiteSpace(p, encoding);
    if (!p || !*p || *p != '<')
        return 0;
    TiXmlDocument *doc = GetDocument();
    p = SkipWhiteSpace(p, encoding);
    if (!p || !*p)
        return 0;
    if (NXU::TiXmlBase::StringEqual(p, "<?xml", true, encoding))
        returnNode = new TiXmlDeclaration();
    else if (NXU::TiXmlBase::StringEqual(p, "<!--", false, encoding))
        returnNode = new TiXmlComment();
    else if (NXU::TiXmlBase::StringEqual(p, "<![CDATA[", false, encoding))
    {
        TiXmlText *text = new TiXmlText("");
        text->SetCDATA(true);
        returnNode = text;
    }
    else if (NXU::TiXmlBase::StringEqual(p, "<!", false, encoding))
        returnNode = new TiXmlUnknown();
    else if (FUN_004B7120((unsigned char)*(p + 1), encoding) || *(p + 1) == '_')
        returnNode = new TiXmlElement("");
    else
        returnNode = new TiXmlUnknown();
    if (returnNode)
        returnNode->parent = this;
    else if (doc)
        doc->SetError(3, 0, 0, 0);
    return returnNode;
}
