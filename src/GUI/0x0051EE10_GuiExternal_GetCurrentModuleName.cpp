#include <windows.h>

namespace std
{
class wstring
{
  public:
    int unk0;
    wchar_t *ptr;
    int pad[3];
    unsigned int mysize;
    unsigned int myres;
    ~wstring();
    const wchar_t *c_str() const
    {
        return myres >= 8 ? ptr : (const wchar_t *)&ptr;
    }
};
} // namespace std

class GuiMovie;
class GuiMovieView;

struct GFxValue
{
    int type;
    int unk4;
    const void *value;
    int unkC;
    GFxValue()
    {
    }
    GFxValue(int t, const void *s) : type(t), value(s)
    {
    }
    void SetString(const wchar_t *s)
    {
        type = 5;
        value = s;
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
    Ptr GetMovieView();
};

class CCModule
{
  public:
    std::wstring ForScript_GetName();
};

class CClientExoApp
{
  public:
    CCModule *GetModule();
};

extern CClientExoApp *g_clientExoApp;

namespace GuiExternal
{
void GetCurrentModuleName(GuiMovie *movie);
}

__forceinline void SetMovieValue(GuiMovie *movie, const GFxValue &value)
{
    movie->GetMovieView().p->SetValue(value);
}
// FUNCTION: 0x0051EE10
void GuiExternal::GetCurrentModuleName(GuiMovie *movie)
{
    if (g_clientExoApp && g_clientExoApp->GetModule())
    {
        GFxValue v1;
        (v1.SetString(g_clientExoApp->GetModule()->ForScript_GetName().c_str()), movie->GetMovieView().p->SetValue(v1));
    }
    else
    {
        GFxValue v2(1, 0);
        movie->GetMovieView().p->SetValue(v2);
    }
}
