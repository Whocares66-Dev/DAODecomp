#include "NXU/TiXmlString.h" // verified class header (tools/adopt.py)
namespace NXU
{
class TiXmlNode
{
  public:
    virtual ~TiXmlNode();
    virtual void vf04();
    virtual void vf08();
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
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual TiXmlNode *Clone();
    void CopyTo(TiXmlNode *) const;
    void LinkEndChild(TiXmlNode *);
    char pad04[0x14];
    TiXmlNode *firstChild;
    char pad1C[0xC];
    TiXmlNode *nextSibling;
};

class TiXmlAttribute
{
  public:
    TiXmlAttribute *Next();
    char pad0[0x14];
    TiXmlString name;
    TiXmlString value;
    char pad1C[4];
};
class TiXmlElement : public TiXmlNode
{
  public:
    void CopyTo(TiXmlElement *) const;
    void SetAttribute(const char *, const char *);
    TiXmlAttribute sentinel;
    TiXmlAttribute *firstAttribute;
};
struct AttributeTextView
{
    const char *rep;
    AttributeTextView(const TiXmlString &s) : rep(s.rep)
    {
    }
};
__forceinline void CopyAttribute(TiXmlElement *target, AttributeTextView name, AttributeTextView value)
{
    target->SetAttribute(name.rep + 8, value.rep + 8);
}
} // namespace NXU
// FUNCTION: 0x008D7490
void NXU::TiXmlElement::CopyTo(TiXmlElement *target) const
{
    TiXmlNode::CopyTo(target);
    TiXmlAttribute *attr = firstAttribute;
    if (attr != &sentinel)
    {
        for (; attr; attr = attr->Next())
            CopyAttribute(target, attr->name, attr->value);
    }
    for (TiXmlNode *node = firstChild; node; node = node->nextSibling)
        target->LinkEndChild(node->Clone());
}
