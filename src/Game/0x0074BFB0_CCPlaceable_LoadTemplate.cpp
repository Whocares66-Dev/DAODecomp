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

struct TagRec {
    int pad0[5];
    int field14;
};

class CCObject {
public:
    virtual void vf00();
    void SetTag(void* tag);
};

// keeps its own CCPlaceable: C2065 'unk1CC' : undeclared identifier
class CCPlaceable : public CCObject {
public:
    virtual void vf00();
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
    virtual int ReadFields(CResGFF* gff, unsigned int* structHandle, unsigned int flags);
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19C();
    virtual void vf1A0();
    virtual void vf1A4();
    virtual void vf1A8();
    virtual void vf1AC();
    virtual void vf1B0();
    virtual void vf1B4();
    virtual void vf1B8();
    virtual void vf1BC();
    virtual int LoadTemplate(ResRef* resref, bool flag, void* tag);

    char pad0[0x1cc - 4];
    std::wstring unk1CC;
};

// FUNCTION: 0x0074BFB0
int CCPlaceable::LoadTemplate(ResRef* resref, bool flag, void* tag)
{
    CExoGFF* gff = new CExoGFF(resref, 0x7fc);
    if (gff->field5c == 0)
    {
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
    this->ReadFields(gff, &root, flag ? 9u : 1u);
    delete gff;
    if (tag != 0 && ((TagRec*)tag)->field14 != 0)
    {
        this->SetTag(tag);
    }
    return 1;
}
