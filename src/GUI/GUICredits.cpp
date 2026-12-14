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

Messages::ClassInfo GUI::GUICredits::s_classInfo = {-1, 0};

extern CClientOptions *g_ClientOptions;
extern const unsigned int DAT_00AF046C;

extern template SmartData::Attribute<ECBase::ECString>::~Attribute();
extern template SmartData::Attribute<ECBase::ECString>::Attribute(const SmartData::Attribute<ECBase::ECString> &);
extern template SmartData::Attribute<unsigned int>::~Attribute();
extern template SmartData::Attribute<unsigned int>::Attribute(const SmartData::Attribute<unsigned int> &);

// FUNCTION: 0x0071F620
void GUI::GUICredits::Close()
{
    MusicController *mc = SoundManager::Get()->music;
    if (mc != 0)
    {
        SoundManager::Get()->music->EndCreditsMusic();
    }
    GUIScene::Close();
    creditsText.Set(L"");
}

// FUNCTION: 0x0071F6C0
GUI::GUICredits::~GUICredits()
{
}

// FUNCTION: 0x0071F760 [thunk]:GUI::GUICredits::`vector deleting destructor'
// FUNCTION: 0x0071F770 [thunk]:GUI::GUICredits::`vector deleting destructor'
// FUNCTION: 0x0071F780 [thunk]:GUI::GUICredits::`vector deleting destructor'

// FUNCTION: 0x0071F790 GUI::GUICredits::GetClassInfo

// FUNCTION: 0x0071F7C0 GUI::GUICredits::RegisterClass

// FUNCTION: 0x0071F800 GUI::GUICredits::GUICredits

// FUNCTION: 0x0071F8B0
unsigned GUI::GUICredits::CountNewlines(const ECBase::ECString *text)
{
    const wchar_t *s = text->c_str();
    unsigned r = 0;
    unsigned i = 0;
    unsigned n = text->size() - 1;
    if (n != 0)
    {
        do
        {
            if (s[i] == L'\r' && s[i + 1] == L'\n')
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

// FUNCTION: 0x0071F960 GUI::GUICredits::`scalar deleting destructor'

// FUNCTION: 0x0071F980
GUI::GUICredits::GUICredits()
    : GUIScene(L"Credits", L"Credits", 6, 0, 0x20), creditsText(), creditsNewlines(0), credits()
{
    SmartData::TokenManager::Get()->RegisterToken(L"GUICredits", this);
    AddNamedMember(L"CreditsText", &creditsText);
    AddNamedMember(L"CreditsNewlines", &creditsNewlines);
}

// FUNCTION: 0x0071FBC0
void GUI::GUICredits::OnShow()
{
    ECBase::ECString text(L"");
    if (g_ClientOptions != 0)
    {
        text = *g_ClientOptions->locale.GetValueAddress();
    }
    Resources res = Resources::Find(credits, DAT_00AF046C);
    if (res.resource != 0)
    {
        ECBase::ECString line;
        const wchar_t *data = static_cast<const wchar_t *>(res.Data());
        unsigned size = res.Size();
        if (size > 2 && data != 0 && *data == 0xfeff)
        {
            size -= 2;
            size >>= 1;
            data += 1;
            line = ECBase::ECString(data, size);
        }
        unsigned n = CountNewlines(&line);
        *creditsNewlines.GetValueAddress() = n;
        *creditsText.GetValueAddress() = line;
    }
    if (SoundManager::Get()->music != 0)
    {
        SoundManager::Get()->music->StartCreditsMusic();
    }
    GUIScene::OnShow();
}
