#include "NXU/TiXmlAttributeSet.h" // verified class header (tools/adopt.py)
namespace NXU
{
void nxu_fprintf(void *, const char *, ...);
class TiXmlNode
{
  public:
    virtual ~TiXmlNode();
    virtual void Print(void *, int) const;
    virtual void Parse();
    virtual void StreamOut();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void *vf30();
    char pad04[0x14];
    TiXmlNode *firstChild;
    TiXmlNode *lastChild;
    char *field20;
    char pad24[4];
    TiXmlNode *nextSibling;
};
// Call bridge for the out-of-line method absent from the shared layout header.
class TiXmlAttributeCalls
{
  public:
    TiXmlAttribute *FUN_008D6090();
};
inline TiXmlAttribute *First(const TiXmlAttributeSet &set)
{
    return set.sentinel.next == &set.sentinel ? 0 : set.sentinel.next;
}
class TiXmlElement : public TiXmlNode
{
  public:
    void Print(void *, int) const;
    TiXmlAttributeSet attributeSet;
};
} // namespace NXU
// FUNCTION: 0x008D6610
void NXU::TiXmlElement::Print(void *file, int depth) const
{
    for (int i = 0; i < depth; ++i)
        nxu_fprintf(file, "\t\t");
    nxu_fprintf(file, "<%s", field20 + 8);
    for (TiXmlAttribute *a = First(attributeSet); a; a = reinterpret_cast<TiXmlAttributeCalls *>(a)->FUN_008D6090())
    {
        nxu_fprintf(file, " ");
        reinterpret_cast<TiXmlNode *>(a)->Print(file, depth);
    }
    if (!firstChild)
        nxu_fprintf(file, " />");
    else if (firstChild == lastChild && firstChild->vf30())
    {
        nxu_fprintf(file, ">");
        firstChild->Print(file, depth + 1);
        nxu_fprintf(file, "</%s>", field20 + 8);
    }
    else
    {
        nxu_fprintf(file, ">");
        for (TiXmlNode *node = firstChild; node; node = node->nextSibling)
        {
            if (!node->vf30())
                nxu_fprintf(file, "\n");
            node->Print(file, depth + 1);
        }
        nxu_fprintf(file, "\n");
        for (int i = 0; i < depth; ++i)
            nxu_fprintf(file, "\t\t");
        nxu_fprintf(file, "</%s>", field20 + 8);
    }
}
