namespace NXU {

class TiXmlElement {
public:
    TiXmlElement(char* value);
    TiXmlElement* Clone();
    void CopyTo(TiXmlElement* target);
    char* Value() { return field20 + 8; }

    int pad0[8];
    char* field20;
    int pad1[(0x50 - 0x24) / 4];
};

}

void* operator new(unsigned int size);

// FUNCTION: 0x008D7500
NXU::TiXmlElement* NXU::TiXmlElement::Clone()
{
    NXU::TiXmlElement* clone = new NXU::TiXmlElement(Value());
    if (!clone)
        return 0;
    CopyTo(clone);
    return clone;
}
