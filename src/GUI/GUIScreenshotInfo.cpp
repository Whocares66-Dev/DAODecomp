#include "GUI/GUIScreenshotInfo.h"

namespace
{
__forceinline void InitEmpty(GUI::GUIScreenshotInfo *screenshot, const ECBase::ECString &filename,
                             const ECBase::ECString &title, const ECBase::ECString &description,
                             const ECBase::ECString &date, const ECBase::ECString &hero,
                             const ECBase::ECString &heroClassID, const ECBase::ECString &status,
                             const ECBase::ECString &type)
{
    screenshot->Init(&filename, &title, &description, &date, &hero, &heroClassID, &status, &type, false, false, true,
                     false);
}
} // namespace

// FUNCTION: 0x00623BC0
GUI::GUIScreenshotInfo::GUIScreenshotInfo()
    : a58(ECBase::ECString()), a80(ECBase::ECString()), aa8(ECBase::ECString()), ad0(ECBase::ECString()),
      af8(ECBase::ECString()), a120(ECBase::ECString()), a148(ECBase::ECString()), a170(ECBase::ECString()), a198(0.0f),
      a1a8(false), attr1b8(false), a1c8(false), a1d8(false)
{
    InitEmpty(this, L"", L"", L"", L"", L"", L"", L"", L"");
}

// FUNCTION: 0x00623FE0
GUI::GUIScreenshotInfo::~GUIScreenshotInfo()
{
}

// FUNCTION: 0x00622350
void GUI::GUIScreenshotInfo::Init(const ECBase::ECString *a, const ECBase::ECString *b, const ECBase::ECString *c,
                                  const ECBase::ECString *d, const ECBase::ECString *e, const ECBase::ECString *f,
                                  const ECBase::ECString *g, const ECBase::ECString *h, bool i, bool j, bool k, bool l)
{
    AddNamedMember(L"Filename", &a58);
    AddNamedMember(L"Title", &a80);
    AddNamedMember(L"Description", &aa8);
    AddNamedMember(L"Date", &ad0);
    AddNamedMember(L"Hero", &af8);
    AddNamedMember(L"HeroClassID", &a120);
    AddNamedMember(L"Status", &a148);
    AddNamedMember(L"Type", &a170);
    AddNamedMember(L"Online", &a1a8);
    AddNamedMember(L"Selected", &attr1b8);
    AddNamedMember(L"Display", &a1c8);
    AddNamedMember(L"InfoChanged", &a1d8);
    AddNamedMember(L"Aspect", &a198);
    a58.Set(*a);
    a80.Set(*b);
    aa8.Set(*c);
    ad0.Set(*d);
    af8.Set(*e);
    a120.Set(*f);
    a148.Set(*g);
    a170.Set(*h);
    a1a8.Set(i);
    attr1b8.Set(j);
    a1c8.Set(k);
    a1d8.Set(l);
    a198.Set(0.0f);
    loaded = false;
    category = 0;
}
