// Candidate for 0x006A27B0 CCCreature::LoadTemplate. Check: python tools/daocheck.py <this file>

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

class CCCreature {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual int ReadFields(CResGFF* gff, unsigned int* structHandle, unsigned int flags);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void SetTag(void* tag);
    virtual void vf1C4();
    virtual void vf1C8();
    virtual void ReleaseAnimationState();
    virtual bool IsDead();
    virtual int LoadTemplate(void* resref, bool flag, void* tag);

    int pad0[(0x1cc - 4) / 4];
    std::wstring unk1CC;
};

// FUNCTION: 0x006A27B0
int CCCreature::LoadTemplate(void* resref, bool flag, void* tag)
{
    CExoGFF* gff = new CExoGFF(resref, 0x7eb);
    if (gff->field5c == 0)
    {
        delete gff;
        {
            std::wstring s(((ResRef*)resref)->ToCString());
        }
        return 0;
    }
    unsigned int root;
    gff->GetRootStruct(&root);
    this->ReadFields(gff, &root, flag ? 9u : 1u);
    const char* text = ((ResRef*)resref)->ToCString();
    unk1CC = text;
    if (tag != 0 && ((TagRec*)tag)->field14 != 0)
    {
        this->SetTag(tag);
    }
    delete gff;
    return 1;
}
