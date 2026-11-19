void __cdecl Free(void* p);

class TiXmlString {
public:
    char* rep_;
    static char nullrep_[12];
    ~TiXmlString() throw() {
        if (rep_ != nullrep_) {
            Free(rep_);
        }
    }
};

class TiXmlBase {
public:
    virtual ~TiXmlBase();
    virtual void vf04() = 0;
    virtual const char * Parse(const char *text, void*prevData, int encoding) = 0;
};

class TiXmlNode : public TiXmlBase {
public:
    virtual ~TiXmlNode();
    virtual void vf0C();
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
    virtual void vf3C() = 0;
    virtual void Accept() = 0;
};

class TiXmlDocument : public TiXmlNode {
public:
    char pad0[0x34 - sizeof(TiXmlNode)];
    TiXmlString value;
    virtual ~TiXmlDocument() throw();
    virtual void vf04();
    virtual const char * Parse(const char *text, void*prevData, int encoding);
    virtual void vf0C();
    virtual void vf10();
    virtual void vf3C();
    virtual void Accept();
};

// FUNCTION: 0x004980C0
TiXmlDocument::~TiXmlDocument() throw()
{
}
