// Candidate for 0x008D78D0 NXU::TiXmlDeclaration::Clone (TinyXML 2.4.3).

void* operator_new(unsigned int size);

extern int DAT_00c3ec58;

namespace NXU {

class TiXmlBase {
public:
    virtual ~TiXmlBase();
    virtual void Print() = 0;
    virtual void Parse() = 0;
    virtual void StreamOut() = 0;
};

class TiXmlNode : public TiXmlBase {
public:
    TiXmlNode(int type);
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
    virtual void* Clone() = 0;
    virtual ~TiXmlNode();
    int pad4[(0x2c - 4) / 4];
};

class TiXmlString {
public:
    TiXmlString() : rep_((char*)&DAT_00c3ec58) {}
    char* rep_;
};

class TiXmlDeclaration : public TiXmlNode {
public:
    TiXmlDeclaration() : TiXmlNode(5) {
    }
    virtual ~TiXmlDeclaration();
    virtual void Print();
    virtual void Parse();
    virtual void StreamOut();
    virtual void vf38();
    virtual void vf3C();
    virtual void* Clone();
    void FUN_008D6D90(TiXmlDeclaration* target);

    TiXmlString version;
    TiXmlString encoding;
    TiXmlString standalone;
};

}

// FUNCTION: 0x008D78D0
void* NXU::TiXmlDeclaration::Clone()
{
    NXU::TiXmlDeclaration* clone = (NXU::TiXmlDeclaration*)operator_new(0x38);
    if (clone != 0) {
        clone->TiXmlDeclaration::TiXmlDeclaration();
        FUN_008D6D90(clone);
        return clone;
    }
    return 0;
}
