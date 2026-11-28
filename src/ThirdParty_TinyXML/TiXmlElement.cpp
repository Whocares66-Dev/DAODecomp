#include "NXU/TiXmlAttributeSet.h"

class TiXmlAttribute
{
  public:
    virtual ~TiXmlAttribute();
};

__forceinline NXU::TiXmlAttribute *First(NXU::TiXmlAttributeSet &attributes)
{
    return attributes.sentinel.next == &attributes.sentinel ? 0 : attributes.sentinel.next;
}

class TiXmlNode
{
  public:
    virtual ~TiXmlNode();
    int unk04[10];
    void Clear();
};
class TiXmlElement : public TiXmlNode
{
  public:
    NXU::TiXmlAttributeSet attributeSet;
    void ClearThis();
};

namespace NXU
{

class TiXmlElement
{
  public:
    TiXmlElement(char *value);
    TiXmlElement *Clone();
    void CopyTo(TiXmlElement *target);
    char *Value()
    {
        return field20 + 8;
    }

    int pad0[8];
    char *field20;
    int pad1[(0x50 - 0x24) / 4];
};

} // namespace NXU

void *operator new(unsigned int size);

// From src/ThirdParty_TinyXML/0x004B5D40_TiXmlElement_ClearThis.cpp
// FUNCTION: 0x004B5D40
void TiXmlElement::ClearThis()
{
    Clear();
    while (First(attributeSet))
    {
        NXU::TiXmlAttribute *attribute = First(attributeSet);
        attributeSet.Remove(attribute);
        delete reinterpret_cast<TiXmlAttribute *>(attribute);
    }
}

// From src/ThirdParty_TinyXML/0x004B6EE0_FUN_004B6EE0.cpp
// FUNCTION: 0x004B6EE0
NXU::TiXmlElement *NXU::TiXmlElement::Clone()
{
    NXU::TiXmlElement *clone = new NXU::TiXmlElement(Value());
    if (!clone)
        return 0;
    CopyTo(clone);
    return clone;
}
