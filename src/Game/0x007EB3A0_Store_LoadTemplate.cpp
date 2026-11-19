// Candidate for 0x007EB3A0 Store::LoadTemplate.

namespace std {
class wstring {
public:
    wstring();
    wstring(const char* text);
    ~wstring();
    wstring& operator=(const wstring& other);
    wchar_t buf[8];
    int pad[3];
};
}

class ResRef {
public:
    void ToString(void* outString);
    char* ToCString();
};

class CResGFF {
public:
    virtual ~CResGFF();
    int GetRootStruct(unsigned int* structHandle);
    int pad[0x16];
    int field5c;
};

class CExoGFF : public CResGFF {
public:
    CExoGFF(void* name, unsigned short resType);
    virtual ~CExoGFF();
    int tail[(0xd8 - 0x60) / 4];
};

class Store {
public:
    virtual ~Store();
    virtual void vf04();
    virtual void vf08();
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
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual int ReadFields(void* gff, void* structRef, unsigned int flags);
    int LoadTemplate(void* resref, bool skipItems, int unused);
    int pad0[0x1cc / 4 - 1];
    std::wstring unk1CC;
};

// FUNCTION: 0x007EB3A0
int Store::LoadTemplate(void* resref, bool skipItems, int unused)
{
    CExoGFF* gff = new CExoGFF(resref, 0x803);
    if (gff->field5c == 0) {
        delete gff;
        {
            std::wstring s;
            ((ResRef*)resref)->ToString(&s);
        }
        return 0;
    }
    unsigned int root;
    gff->GetRootStruct(&root);
    const char* text = ((ResRef*)resref)->ToCString();
    unk1CC = text;
    this->ReadFields(gff, &root, skipItems ? 9u : 1u);
    delete gff;
    return 1;
}
