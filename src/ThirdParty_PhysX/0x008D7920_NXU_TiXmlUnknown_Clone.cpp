// Candidate for 0x008D7920 NXU::TiXmlUnknown::Clone.

void* operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace NXU {

class TiXmlBase {
public:
    virtual ~TiXmlBase();
    virtual void Print();
    virtual void Parse();
    virtual void StreamOut();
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
    virtual TiXmlNode* Clone() const;
    virtual ~TiXmlNode();
    void CopyTo(TiXmlNode* target) const;
    char pad0[0x2c - 4];
};

class TiXmlUnknown : public TiXmlNode {
public:
    TiXmlUnknown() : TiXmlNode(3) {}
    virtual ~TiXmlUnknown();
    virtual void Print();
    virtual void Parse();
    virtual void StreamOut();
    virtual void vf28();
    virtual void vf2C();
    virtual TiXmlNode* Clone() const;
};

}

// FUNCTION: 0x008D7920
NXU::TiXmlNode* NXU::TiXmlUnknown::Clone() const
{
    void* mem = operator_new(0x2c);
    if (mem) {
        TiXmlUnknown* clone = new (mem) TiXmlUnknown();
        CopyTo(clone);
        return clone;
    }
    return 0;
}
