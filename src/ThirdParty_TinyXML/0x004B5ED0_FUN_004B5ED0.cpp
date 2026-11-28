#include <stdio.h>
class TiXmlNode
{
  public:
    virtual ~TiXmlNode();
    virtual void Print(FILE *, int) const;
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual TiXmlNode *ToText();
    char pad4[0x14];
    TiXmlNode *firstChild;
    TiXmlNode *lastChild;
    char *valueRep;
    char pad24[4];
    TiXmlNode *next;
};
namespace NXU
{
class TiXmlAttribute
{
  public:
    virtual ~TiXmlAttribute();
    virtual void Print(FILE *, int) const;
    void *Next();
};
} // namespace NXU
class TiXmlAttributeSet
{
  public:
    char sentinel[0x20];
    NXU::TiXmlAttribute *firstAttribute;
    NXU::TiXmlAttribute *First() const
    {
        return firstAttribute == (NXU::TiXmlAttribute *)sentinel ? 0 : firstAttribute;
    }
};
class TiXmlElement : public TiXmlNode
{
  public:
    TiXmlAttributeSet attributeSet;
    void Print(FILE *, int) const;
};
// Prints an XML element, its attributes, and children.
// FUNCTION: 0x004B5ED0
void TiXmlElement::Print(FILE *cfile, int depth) const
{
    int i;
    for (i = 0; i < depth; i++)
        fprintf(cfile, "    ");
    fprintf(cfile, "<%s", valueRep + 8);
    NXU::TiXmlAttribute *attrib = attributeSet.First();
    for (; attrib; attrib = (NXU::TiXmlAttribute *)attrib->Next())
    {
        fprintf(cfile, " ");
        attrib->Print(cfile, depth);
    }
    if (!firstChild)
        fprintf(cfile, " />");
    else if (firstChild == lastChild && firstChild->ToText())
    {
        fprintf(cfile, ">");
        firstChild->Print(cfile, depth + 1);
        fprintf(cfile, "</%s>", valueRep + 8);
    }
    else
    {
        fprintf(cfile, ">");
        for (TiXmlNode *node = firstChild; node; node = node->next)
        {
            if (!node->ToText())
                fprintf(cfile, "\n");
            node->Print(cfile, depth + 1);
        }
        fprintf(cfile, "\n");
        for (i = 0; i < depth; ++i)
            fprintf(cfile, "    ");
        fprintf(cfile, "</%s>", valueRep + 8);
    }
}
