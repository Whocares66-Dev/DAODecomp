void* __cdecl operator_new(unsigned int size);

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
    virtual TiXmlNode* Clone() = 0;
    virtual ~TiXmlNode();
    void CopyTo(TiXmlNode* target);
};

class TiXmlComment : public TiXmlNode {
public:
    TiXmlComment(int type) : TiXmlNode(type) {}
    virtual ~TiXmlComment();
    virtual void Print();
    virtual void Parse();
    virtual void StreamOut();
    virtual void vf20();
    virtual void vf24();
    virtual TiXmlComment* Clone();
};
}

// FUNCTION: 0x008D76E0
NXU::TiXmlComment* NXU::TiXmlComment::Clone()
{
    NXU::TiXmlComment* p = (NXU::TiXmlComment*)operator_new(0x2c);
    if (p != 0) {
        p->NXU::TiXmlComment::TiXmlComment(2);
        this->CopyTo(p);
        return p;
    }
    return 0;
}
