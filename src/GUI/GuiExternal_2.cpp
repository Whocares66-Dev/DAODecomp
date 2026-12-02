#include <windows.h>
#include "ECBase/ECString.h"

class GuiMovie;
class GuiMovieView;

struct GFxValue
{
    int type;
    int unk4;
    double number;
    GFxValue(int t, double n) : type(t), number(n)
    {
    }
};

struct RefObj
{
    int unk0;
    void(__fastcall *fn4)(GuiMovieView *self, int zero);
};

class GuiMovieView
{
  public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void unk94();
    virtual void unk98();
    virtual void unk9C();
    virtual void unkA0();
    virtual void unkA4();
    virtual void SetValue(const GFxValue &v);
    int pad4;
    RefObj *refObj8;
};

class Ptr
{
  public:
    GuiMovieView *p;
    ~Ptr()
    {
        if (p)
            p->refObj8->fn4(p, 0);
    }
};

class GuiMovie
{
  public:
    unsigned int AddTokenObserver(ECBase::ECString *label, ECBase::ECString *tokenPath, ECBase::ECString *extra);
    Ptr GetMovieView();
};

struct TokenInfo
{
    char pad0[8];
    const char *label;
    char pad1[0xc];
    const char *extra;
    char pad2[0xc];
    const char *tokenPath;
};

namespace GuiExternal
{
void AddTokenObserver(GuiMovie *movie, const TokenInfo *info);
}

namespace SmartData
{
class Token
{
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual int vf13();
};

class TokenManager
{
  public:
    static TokenManager *Get();
    Token *Find(ECBase::ECString *name, unsigned int zero);
};
} // namespace SmartData

namespace Messages
{
void *FromGFxValues(void *name, void *args, unsigned int count);
}

struct SendArgs
{
    int pad0[2];
    const char *name;
};

namespace GuiExternal
{
void *BuildSendMessage(void *out, void *args, unsigned int count);
}

// From src/GUI/0x0051CD50_GuiExternal_AddTokenObserver.cpp
// FUNCTION: 0x0051CD50
void GuiExternal::AddTokenObserver(GuiMovie *movie, const TokenInfo *info)
{
    const char *lb = info->label;
    ECBase::ECString label(lb);
    const char *ex = info->extra;
    ECBase::ECString extra(ex);
    const char *tp = info->tokenPath;
    ECBase::ECString tokenPath(tp);
    unsigned int r = movie->AddTokenObserver(&label, &tokenPath, &extra);
    movie->GetMovieView().p->SetValue(GFxValue(3, (double)r));
}

// From src/GUI/0x00524E30_GuiExternal_BuildSendMessage.cpp
// FUNCTION: 0x00524E30
void *GuiExternal::BuildSendMessage(void *out, void *args, unsigned int count)
{
    volatile int tmp = 0;
    int *o = (int *)out;
    if (args != 0 && count > 0)
    {
        const char *name = ((SendArgs *)args)->name;
        ECBase::ECString whole(name);
        unsigned int dot = (unsigned int)whole.find_last_of(L".", 0xffffffff);
        ECBase::ECString head = whole.CheckedSubstring(0, dot);
        ECBase::ECString tail = whole.CheckedSubstring(dot + 1, 0xffffffff);
        SmartData::Token *t = SmartData::TokenManager::Get()->Find(&head, 0);
        if (t)
        {
            int r = t->vf13();
            if (r)
            {
                void *p = Messages::FromGFxValues(&tail, (char *)args + 0x10, count - 1);
                if (p)
                {
                    o[0] = r;
                    o[1] = (int)p;
                    return out;
                }
            }
        }
    }
    o[0] = 0;
    o[1] = 0;
    return out;
}
