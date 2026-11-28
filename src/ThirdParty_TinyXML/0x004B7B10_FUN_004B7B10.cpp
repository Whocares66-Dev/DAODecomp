#include <stddef.h>
class TiXmlParsingData;
class TiXmlDocument
{
  public:
    void SetError(int, const char *, TiXmlParsingData *, int);
};
class TiXmlBase
{
  public:
    static const char *SkipWhiteSpace(const char *, int);
    static bool condenseWhiteSpace;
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
    virtual ~TiXmlNode();
    virtual void Print() const;
    virtual const char *Parse(const char *, TiXmlParsingData *, int);
    TiXmlDocument *GetDocument();
    TiXmlNode *LinkEndChild(TiXmlNode *);
    TiXmlNode *FUN_004B78E0(const char *, int);
};
class TiXmlText : public TiXmlNode
{
    char pad[0x2c];

  public:
    TiXmlText(const char *);
    bool Blank() const;
};
class TiXmlElement : public TiXmlNode
{
  public:
    const char *FUN_004B7B10(const char *, TiXmlParsingData *, int);
};
// Reads the element's child nodes and text until its closing tag.
// FUNCTION: 0x004B7B10
const char *TiXmlElement::FUN_004B7B10(const char *p, TiXmlParsingData *data, int encoding)
{
    TiXmlDocument *document = GetDocument();
    const char *pWithWhiteSpace = p;
    p = SkipWhiteSpace(p, encoding);
    while (p && *p)
    {
        if (*p != '<')
        {
            TiXmlText *textNode = new TiXmlText("");
            if (!textNode)
            {
                if (document)
                    document->SetError(3, 0, 0, encoding);
                return 0;
            }
            if (TiXmlBase::condenseWhiteSpace)
                p = textNode->Parse(p, data, encoding);
            else
                p = textNode->Parse(pWithWhiteSpace, data, encoding);
            if (!textNode->Blank())
                LinkEndChild(textNode);
            else
                delete textNode;
        }
        else
        {
            if (NXU::TiXmlBase::StringEqual(p, "</", false, encoding))
                return p;
            TiXmlNode *node = FUN_004B78E0(p, encoding);
            if (node)
            {
                p = node->Parse(p, data, encoding);
                LinkEndChild(node);
            }
            else
                return 0;
        }
        pWithWhiteSpace = p;
        p = SkipWhiteSpace(p, encoding);
    }
    if (!p)
    {
        if (document)
            document->SetError(6, 0, 0, encoding);
    }
    return p;
}
