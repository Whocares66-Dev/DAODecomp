namespace NXU {

class TiXmlDocument {
public:
    TiXmlDocument();
    void CopyTo(TiXmlDocument* target);
    TiXmlDocument* Clone();
    char pad0[0x48];
};

}

// FUNCTION: 0x004B6460
NXU::TiXmlDocument* NXU::TiXmlDocument::Clone()
{
    NXU::TiXmlDocument* clone = new NXU::TiXmlDocument();
    if (!clone) {
        return 0;
    }
    this->CopyTo(clone);
    return clone;
}
