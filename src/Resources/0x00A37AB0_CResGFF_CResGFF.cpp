// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): Score 4: all 849
// bytes identical, sole name reference at +0x252. Inline narrow-string
// c_str/destruction and ResRef-valued CopyLowered fixed stack layout; offset
// locals and early failure returns matched all remaining instructions. Tried
// genuine constructor-local static declarations, qualifiers, scope positions,
// version temporary types, barriers and volatile loads; checker misdemangles
// constructor-local static as ?1???0CResGFF::s_versionString. NAME: 0x00C1CBB4
// CResGFF::CResGFF::s_versionString cannot be right as an externally qualified
// declaration because CResGFF::CResGFF is a constructor, not a type (VC8
// C3083); truthful local-static spelling is rejected by tools/daodb.py. See
// scratch/0x00A37AB0/name_issue.txt. No fake nested class or namespace.
#include <string.h>

namespace std
{
class string
{
  public:
    int unk0;
    union {
        char buf[16];
        char *ptr;
    } data;
    unsigned size_, capacity18;
    const char *c_str() const
    {
        return capacity18 >= 16 ? data.ptr : data.buf;
    }
    ~string()
    {
        if (capacity18 >= 16)
            operator delete(data.ptr);
    }
};
class wstring
{
  public:
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t *ptr;
    } data;
    unsigned size_, cap_;
    wstring(const char *s);
    ~wstring();
    wstring &append(unsigned int count, wchar_t ch);
    wstring &append(const wstring &s);
    string FUN_004C3AE0();
};
} // namespace std

namespace ECBase
{
class ECString
{
  public:
    int unk0;
    void *ptr4;
    int pad8[4];
    unsigned int capacity18;
    bool HasExtensionOfThree(std::wstring *s);
};
} // namespace ECBase

#include "ResRef.h"

class CResRef
{
  public:
    ResRef CopyLowered(ResRef *src);
};

#include "Stub.h"

class ECLog
{
  public:
    void DisableChannel(unsigned short channel);
};

namespace EngineServices
{
void *Get();
ECLog *GetLog();
} // namespace EngineServices

namespace ECFileAccess
{
namespace Aliases
{
ECBase::ECString *Get();
}
} // namespace ECFileAccess

class ECResMan
{
  public:
    std::wstring GetExtensionForType(int *type);
};

class Resources
{
  public:
    int resource;
    Resources();
    ~Resources();
    void *Data();
    void Release();
    Resources &operator=(const Resources &other);
    static Resources Find(std::wstring *name, unsigned int type);
};

extern unsigned int DAT_00AF046C;
// Stand-in for the constructor-local static; see name_issue.txt.

class CResGFF
{
  public:
    static const char *s_versionString;
    CResGFF(unsigned short resType, void *fileType, ResRef *name);
    virtual ~CResGFF();
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int *unk1C;
    int *unk20;
    int unk24;
    int *unk28;
    int unk2C;
    int *unk30;
    int unk34;
    int *unk38;
    int unk3C;
    int *unk40;
    int unk44;
    int unk48;
    int *unk4C;
    int unk50;
    int unk54;
    unsigned char unk58[4];
    int unk5C;
    int unk60;
    int unk64;
    ResRef ref;
    char pad6[3];
    Resources resource;
    int unkB0;
};

// FUNCTION: 0x00A37AB0
CResGFF::CResGFF(unsigned short resType, void *fileType, ResRef *name)
{
    void *ft = fileType;
    CResGFF *self = this;
    int zero = 0;
    if (EngineServices::Get() != 0)
    {
        EngineServices::GetLog()->DisableChannel(0x17);
    }
    unk1C = (int *)zero;
    unk20 = (int *)zero;
    unk24 = zero;
    unk28 = (int *)zero;
    unk2C = zero;
    unk30 = (int *)zero;
    unk34 = zero;
    unk38 = (int *)zero;
    unk3C = zero;
    unk40 = (int *)zero;
    unk44 = zero;
    unk48 = zero;
    unk4C = (int *)zero;
    unk50 = zero;
    unk54 = zero;
    unk4 = 0x6e;
    unk8 = 0x286;
    unkC = 0x62;
    unk10 = 0x72c;
    unk14 = 0xfd4;
    unk18 = 0xfd4;
    unk5C = zero;
    unk60 = zero;
    unk64 = zero;
    unkB0 = zero;
    char *dst = (char *)&unk58;
    *(int *)dst = 0x20202020;
    strncpy(dst, ((std::wstring *)ft)->FUN_004C3AE0().c_str(), 3);
    // The discarded ResRef result supplies the original 65-byte stack temporary.
    ((CResRef *)((char *)this + 0x68))->CopyLowered(name);
    std::wstring base(name->ToCString());
    if (!ECFileAccess::Aliases::Get()->HasExtensionOfThree(&base))
    {
        base.append(1, 0x2e);
        unsigned int t = resType;
        base.append(((ECResMan *)ECFileAccess::Aliases::Get())->GetExtensionForType((int *)&t));
    }
    resource = Resources::Find(&base, DAT_00AF046C);
    if (resource.resource != 0)
    {
        int *p = (int *)(&resource)->Data();
        unk1C = p;
        if (*p != ((unsigned char)dst[0] | unk58[1] << 8 | unk58[2] << 16 | unk58[3] << 24))
        {
            unk1C = 0;
            return;
        }
        else
        {
            int ver = p[1];
            if (ver != ((unsigned char)s_versionString[0] | (unsigned char)s_versionString[1] << 8 |
                        (unsigned char)s_versionString[2] << 16 | (unsigned char)s_versionString[3] << 24))
            {
                unk1C = 0;
                return;
            }
            {
                if (p[3] != 0)
                {
                    int offset = p[2];
                    unk20 = (int *)((char *)(&resource)->Data() + offset);
                }
                p = unk1C;
                if (p[5] != 0)
                {
                    int offset = p[4];
                    unk28 = (int *)((char *)(&resource)->Data() + offset);
                }
                p = unk1C;
                if (p[7] != 0)
                {
                    int offset = p[6];
                    unk30 = (int *)((char *)(&resource)->Data() + offset);
                }
                p = unk1C;
                if (p[9] != 0)
                {
                    int offset = p[8];
                    unk38 = (int *)((char *)(&resource)->Data() + offset);
                }
                p = unk1C;
                if (p[11] != 0)
                {
                    int offset = p[10];
                    unk40 = (int *)((char *)(&resource)->Data() + offset);
                }
                p = unk1C;
                if (p[13] != 0)
                {
                    int offset = p[12];
                    unk4C = (int *)((char *)(&resource)->Data() + offset);
                }
                unk60 = 1;
                unk5C = 1;
                unk64 = 1;
                return;
            }
        }
    }
    return;
}
