#include "NXU/TiXmlAttributeSet.h"

class TiXmlAttribute {
public:
    virtual ~TiXmlAttribute();
};

__forceinline NXU::TiXmlAttribute* First(NXU::TiXmlAttributeSet& attributes) {
    return attributes.sentinel.next == &attributes.sentinel ? 0 : attributes.sentinel.next;
}

class TiXmlNode {
public:
    virtual ~TiXmlNode();
    int unk04[10];
    void Clear();
};
class TiXmlElement : public TiXmlNode {
public:
    NXU::TiXmlAttributeSet attributeSet;
    void ClearThis();
};
// FUNCTION: 0x004B5D40
void TiXmlElement::ClearThis() {
    Clear();
    while (First(attributeSet)) {
        NXU::TiXmlAttribute* attribute = First(attributeSet);
        attributeSet.Remove(attribute);
        delete reinterpret_cast<TiXmlAttribute*>(attribute);
    }
}
