namespace NXU {
class TiXmlAttribute {
public:
    virtual ~TiXmlAttribute();
    int unk04[6];
    TiXmlAttribute* prev;
    TiXmlAttribute* next;
};
class TiXmlAttributeSet {
public:
    TiXmlAttribute sentinel;
    TiXmlAttribute* First() { return sentinel.next == &sentinel ? 0 : sentinel.next; }
    void Remove(TiXmlAttribute* attribute);
};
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
    while (attributeSet.First()) {
        NXU::TiXmlAttribute* attribute = attributeSet.First();
        attributeSet.Remove(attribute);
        delete attribute;
    }
}
