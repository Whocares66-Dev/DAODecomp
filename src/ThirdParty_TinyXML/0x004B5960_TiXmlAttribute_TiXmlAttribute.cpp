#include <string.h>

namespace TiXmlString {

extern int nullrep_;

class TiXmlString {
public:
    TiXmlString() : rep(&nullrep_) {}
    ~TiXmlString();
    TiXmlString& assign(const char* s, unsigned len);
    TiXmlString& operator=(const char* copy) { return assign(copy, (unsigned)strlen(copy)); }
    int* rep;
};

class TiXmlBase {
public:
    TiXmlBase() { unk8 = -1; unk4 = -1; unkC = 0; }
    virtual ~TiXmlBase();
    virtual void Print() = 0;
    virtual void Parse() = 0;
    virtual void StreamOut() = 0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
};

class TiXmlAttribute : public TiXmlBase {
public:
    TiXmlAttribute(const char* n, const char* v);
    virtual ~TiXmlAttribute();
    virtual void Print();
    virtual void Parse();
    virtual void StreamOut();
    TiXmlString name;
    TiXmlString value;
    int unk1C;
    int unk20;
};

}

// FUNCTION: 0x004B5960
TiXmlString::TiXmlAttribute::TiXmlAttribute(const char* _name, const char* _value)
{
    name = _name;
    value = _value;
    unk10 = 0;
    unk20 = 0;
    unk1C = 0;
}
