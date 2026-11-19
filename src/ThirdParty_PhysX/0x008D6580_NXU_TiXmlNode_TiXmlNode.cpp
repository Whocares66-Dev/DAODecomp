// Candidate for 0x008D6580 NXU::TiXmlNode::~TiXmlNode.

void __cdecl operator_delete(void* p);
extern int DAT_00C3EC58;

namespace NXU {

class TiXmlNode;

struct TiXmlStrBuf {
    void* ptr;
    ~TiXmlStrBuf() {
        if (ptr != (void*)&DAT_00C3EC58) {
            operator_delete(ptr);
        }
    }
};

class TiXmlBase {
public:
    virtual ~TiXmlBase() {}
    virtual void Print() = 0;
    virtual void Parse() = 0;
    virtual void StreamOut() = 0;
};

class TiXmlNode : public TiXmlBase {
public:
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
    char pad0[0x14];
    TiXmlNode* firstChild;
    char pad1[4];
    TiXmlStrBuf value;
    char pad2[4];
    TiXmlNode* nextSibling;
};

}

// FUNCTION: 0x008D6580
NXU::TiXmlNode::~TiXmlNode()
{
    TiXmlNode* p = firstChild;
    while (p != 0) {
        TiXmlNode* cur = p;
        p = p->nextSibling;
        delete cur;
    }
}
