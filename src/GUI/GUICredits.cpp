#include "PCH/GUIPCH.h"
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

#undef GetClassInfo
#undef RegisterClass

extern template __declspec(noinline) std::wstring::~basic_string();

extern CClientOptions *g_ClientOptions;
extern const unsigned int DAT_00AF046C;

template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::~Attribute();
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::
    Attribute(const SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                         SmartData::ObserverNotification> &);
template <>
SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::~Attribute();
template <>
SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::
    Attribute(const SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                         SmartData::ObserverNotification> &);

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

// FUNCTION: 0x0071F790 GUI::GUICredits::GetClassInfo

// FUNCTION: 0x0071F7C0 GUI::GUICredits::RegisterClass

// FUNCTION: 0x0071F800
GUI::GUICredits::GUICredits(const GUICredits &other)
    : GUIScene(other), attrString(other.attrString), data0e8(other.data0e8), credits(other.credits)
{
}

template <>
inline const wchar_t *std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::c_str() const
{
    return (_BUF_SIZE <= _Myres ? _Bx._Ptr : _Bx._Buf);
}

template <>
inline std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::size_type std::basic_string<
    wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::size() const
{
    return _Mysize;
}

// FUNCTION: 0x0071F8B0
unsigned GUI::GUICredits::CountNewlines(std::wstring *text)
{
    const wchar_t *s = text->c_str();
    unsigned r = 0;
    unsigned i = 0;
    unsigned n = (unsigned)text->size() - 1;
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
    Resources res = Resources::Find(credits, DAT_00AF046C);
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
