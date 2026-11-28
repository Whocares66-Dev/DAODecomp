
// best attempt, score 320 (0 = match), GPT-6.1 Terra (Codex): Best score 320,
// first difference +0xe9; remaining differences include resource failure
// cleanup branch layout and success/failure cleanup at +0x169 through +0x225.
// Reused the type and root local to align the frame, modeled returned wstring
// and resource temporaries and destructors, and tried return types, conditional
// inversions, goto and direct returns, and delete ordering; these matched the
// prefix through +0xe5 but compiler still shares and orders cleanup blocks
// differently. Suspect source control flow or destructor semantics govern block
// placement. Candidate for 0x00755820 CCItem::LoadTemplate.

#include "ResRef.h" // verified class header (tools/adopt.py)
namespace std
{
class wstring
{
  public:
    wstring();
    wstring(const wchar_t *text);
    ~wstring();
    void append(const void *right);
    void append(const wchar_t *ptr);
    char buf[16];
    int pad[3];
};
} // namespace std

class ECString
{
  public:
    bool HasExtensionOfThree(std::wstring *s);
    char buf[0x1c];
};

class ECResMan
{
  public:
    std::wstring GetExtensionForType(unsigned int *type);
};

namespace ECFileAccess
{
namespace Aliases
{
unsigned int Get();
}
} // namespace ECFileAccess

namespace Gff4
{
struct StructReader
{
    int data[7];
};
class ImageView
{
  public:
    void *data;
    unsigned int size;
    StructReader GetRootStructReader();
};
} // namespace Gff4

class Resources
{
  public:
    void *resource;
    int Size();
    void *Data();
    void Release();
    __forceinline ~Resources()
    {
        Release();
    }
    static Resources Find(std::wstring *name, int type);
};

class CResGFF
{
  public:
    virtual ~CResGFF();
    int GetRootStruct(unsigned int *structHandle);
    int pad[0x16];
    int field5c;
};

class CExoGFF : public CResGFF
{
  public:
    CExoGFF(void *name, unsigned short resType);
    virtual ~CExoGFF();
    int tail[(0xd8 - 0x60) / 4];
};

class CCObject
{
  public:
    void SetTag(void *tagWstring);
};

class CCItem
{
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
    virtual unsigned char LoadPlacementFromStruct(void *gff4Struct, int b);
    virtual int ReadFields(CResGFF *gff, unsigned int *structHandle, unsigned int flags);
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
    virtual int LoadTemplate(void *resref, bool flag, void *tagInfo);
    virtual void vf1C4();
    virtual void vf1C8();
};

extern int DAT_00af046c;

// FUNCTION: 0x00755820
int CCItem::LoadTemplate(void *resref, bool flag, void *tagInfo)
{
    if (tagInfo != 0 && ((int *)tagInfo)[5] != 0)
    {
        ((CCObject *)this)->SetTag(tagInfo);
    }
    std::wstring local2c;

    Gff4::ImageView view;
    unsigned int local58;
    ((ResRef *)resref)->ToString(&local2c);

    if (!((ECString *)ECFileAccess::Aliases::Get())->HasExtensionOfThree(&local2c))
    {
        local2c.append(L".");
        local58 = 0x7e9;
        local2c.append(&((ECResMan *)ECFileAccess::Aliases::Get())->GetExtensionForType(&local58));
    }
    Resources res = Resources::Find(&local2c, DAT_00af046c);
    if (!res.resource)
        return 0;
    {
        int size = res.Size();
        view.data = res.Data();
        view.size = size;
        int *d = (int *)view.data;
        if (d && view.size > 0x1c && d[0] == 0x20464647 && d[1] == 0x302e3456)
        {
            if (!LoadPlacementFromStruct(&view.GetRootStructReader(), flag ? 9u : 1u))
                return 0;
            goto success;
        }
        CExoGFF *gff = new CExoGFF(resref, 0x7e9);
        if (!gff->field5c)
        {
            delete gff;
            return 0;
        }
        gff->GetRootStruct(&local58);
        if (!ReadFields(gff, &local58, flag ? 9u : 1u))
        {
            delete gff;
            return 0;
        }
        delete gff;
    }
success:
    return 1;
}
