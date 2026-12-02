#include "GUI/GUICredits.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "SmartData/TokenManager.h"
#include "SoundManager.h"
#include "MusicController.h"
#include "CClientOptions.h"
#include "Resources.h"
#include <string>

Messages::ClassInfo GUI::GUICredits::s_classInfo = {-1, 0};

#pragma warning(disable : 4716)

#undef GetClassInfo
#undef RegisterClass

extern template __declspec(noinline) std::wstring::~basic_string();
template <> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t> &);
template <> std::basic_string<wchar_t>::basic_string();

extern CClientOptions *g_ClientOptions;
extern const unsigned int DAT_00AF046C;

// FUNCTION: 0x0071F620
void GUI::GUICredits::Close()
{
    MusicController *mc = SoundManager::Get()->music;
    if (mc != 0)
    {
        SoundManager::Get()->music->EndCreditsMusic();
    }
    GUIScene::Close();
    attrString.Set(L"");
}

// FUNCTION: 0x0071F6C0
GUI::GUICredits::~GUICredits()
{
}

// FUNCTION: 0x0071F790
Messages::ClassInfo *GUI::GUICredits::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0071F7C0
int GUI::GUICredits::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x0071F800
GUI::GUICredits::GUICredits(const GUICredits &other)
    : GUIScene(other), attrString(other.attrString), data0e8(other.data0e8), credits(other.credits)
{
}

// FUNCTION: 0x0071F8B0
unsigned GUI::GUICredits::CountNewlines(std::wstring *text)
{
    int *w = (int *)text;
    const wchar_t *s;
    if ((unsigned)w[6] >= 8)
    {
        s = (const wchar_t *)w[1];
    }
    else
    {
        s = (const wchar_t *)&w[1];
    }
    unsigned r = 0;
    unsigned i = 0;
    unsigned n = (unsigned)w[5];
    n = n - 1;
    if (n != 0)
    {
        do
        {
            if (s[i] == 0xd && s[i + 1] == 10)
            {
                r = r + 1;
            }
            i = i + 1;
        } while (i < n);
    }
    return r;
}

// FUNCTION: 0x0071F8F0
SmartData::SmartObject *GUI::GUICredits::Clone()
{
    return new GUICredits(*this);
}

// FUNCTION: 0x0071F980
GUI::GUICredits::GUICredits() : GUIScene(L"Credits", L"Credits", 6, 0, 0x20), attrString(), data0e8(0), credits()
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUICredits", this);
    AddNamedMember(L"CreditsText", &attrString);
    AddNamedMember(L"CreditsNewlines", &data0e8);
}

// FUNCTION: 0x0071FBC0
void GUI::GUICredits::OnShow()
{
    ECBase::ECString text(L"");
    if (g_ClientOptions != 0)
    {
        text = *g_ClientOptions->attr118.GetValueAddress();
    }
    Resources res = Resources::Find(&credits, DAT_00AF046C);
    if (res.resource != 0)
    {
        unsigned short *data;
        ECBase::ECString line;
        data = (unsigned short *)res.Data();
        unsigned size = (unsigned)res.Size();
        if (size > 2 && data != 0 && *data == 0xfeff)
        {
            size -= 2;
            size >>= 1;
            data += 1;
            line = ECBase::ECString((const wchar_t *)data, size);
        }
        unsigned n = CountNewlines((std::wstring *)&line);
        *data0e8.GetValueAddress() = n;
        *attrString.GetValueAddress() = line;
    }
    if (SoundManager::Get()->music != 0)
    {
        SoundManager::Get()->music->StartCreditsMusic();
    }
    GUIScene::OnShow();
}
