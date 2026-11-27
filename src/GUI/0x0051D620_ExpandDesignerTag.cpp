// Candidate for 0x0051D620 ExpandDesignerTag. Check: python tools/job_daocheck.py <this file>
#include "LocString.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "CCParty.h"
#include "Eclipse/GroupedInputMappings.h"

extern CClientOptions* g_ClientOptions;

// FUNCTION: 0x0051D620
ECBase::ECString __cdecl ExpandDesignerTag(ECBase::ECString& tag)
{
    Eclipse::GroupedInputMappings* input = Eclipse::GroupedInputMappings::Get();
    if (!g_clientExoApp->GetParty())
    {
        return tag;
    }

    bool swapMouse = g_ClientOptions->swapMouseButtons.Get();

    switch (tag.Crc32())
    {
    case 0x3099b859:
        return *(ECBase::ECString*)input->GetKeyText(L"MoveCameraLeft");
    case 0x4cc64741:
        return *(ECBase::ECString*)input->GetKeyText(L"MoveCameraRight");
    case 0x90d8965e:
        return *(ECBase::ECString*)input->GetKeyText(L"ZoomIn");
    case 0x7df5ce9c:
        return *(ECBase::ECString*)input->GetKeyText(L"ZoomOut");
    case 0x1a7cdc63:
        return *(ECBase::ECString*)input->GetKeyText(L"RunCharacterForward");
    case 0x573560af:
        return *(ECBase::ECString*)input->GetKeyText(L"RunCharacterBackward");
    case 0xd036f9cd:
        return *(ECBase::ECString*)input->GetKeyText(L"RunCharacterRight");
    case 0x81036069:
        return *(ECBase::ECString*)input->GetKeyText(L"RunCharacterLeft");
    case 0x592ce0fd:
        return *(ECBase::ECString*)input->GetKeyText(L"TogglePause");
    case 0xc94b01fd:
        return *(ECBase::ECString*)input->GetKeyText(L"ToggleCharacterRecord");
    case 0x2022a75b:
        return *(ECBase::ECString*)input->GetKeyText(L"ToggleJournal");
    case 0x9cc1864e:
        return *(ECBase::ECString*)input->GetKeyText(L"ToggleInventory");
    case 0xc17f2f43:
        return *(ECBase::ECString*)input->GetKeyText(L"ToggleSkills");
    case 0xcb64b7e5:
        return *(ECBase::ECString*)input->GetKeyText(L"ToggleSpellsTalents");
    case 0xe20aece1:
        return *(ECBase::ECString*)input->GetKeyText(L"ToggleMap");
    case 0xe3822346:
        return *(ECBase::ECString*)input->GetKeyText(L"ToggleMainMenu");
    case 0xfe490e28:
        return *(ECBase::ECString*)input->GetKeyText(L"ToggleTactics");
    case 0xc98d7d59:
        return *(ECBase::ECString*)input->GetKeyText(L"ToggleFullPartySelect");
    case 0x1addb8d9:
        return *(ECBase::ECString*)input->GetKeyText(L"SelectPartyMember1");
    case 0x9c49ca77:
        return *(ECBase::ECString*)input->GetKeyText(L"SelectPartyMember2");
    case 0x571519d2:
        return *(ECBase::ECString*)input->GetKeyText(L"SelectPartyMember3");
    case 0x4a10296a:
        return *(ECBase::ECString*)input->GetKeyText(L"SelectPartyMember4");
    case 0x4e30bcd8:
        return *(ECBase::ECString*)input->GetKeyText(L"SwapWeaponSets");
    case 0x9520567d:
        return *(ECBase::ECString*)input->GetKeyText(L"ToggleRunWalk");
    case 0xcf740346:
        return *(ECBase::ECString*)input->GetKeyText(L"ToggleHoldParty");
    case 0xce4cb1b8:
        return *(ECBase::ECString*)input->GetKeyText(L"QuickSave");
    case 0xaec865a0:
        return *(ECBase::ECString*)input->GetKeyText(L"QuickLoad");
    case 0x07cc5686:
        return *(ECBase::ECString*)input->GetKeyText(L"HighlightObjects");
    case 0xdd2671d2:
        return *(ECBase::ECString*)input->GetKeyText(L"Screenshot");
    case 0x4fbe9dfd:
        return *(swapMouse ? LocString(0x6171c) : LocString(0x6171b)).GetText();
    case 0x2270e9d4:
        return *(swapMouse ? LocString(0x6171b) : LocString(0x6171c)).GetText();
    case 0xad658054:
        return *(swapMouse ? LocString(0x50bd7) : LocString(0x50bd8)).GetText();
    case 0xad5c18ad:
        return *(swapMouse ? LocString(0x50bd8) : LocString(0x50bd7)).GetText();
    case 0x1f929ced:
        return *(swapMouse ? LocString(0x6171e) : LocString(0x6171d)).GetText();
    case 0xe5fe4f5a:
        return *(swapMouse ? LocString(0x6171d) : LocString(0x6171e)).GetText();
    case 0x47c01040:
        return *(swapMouse ? LocString(0x61720) : LocString(0x6171f)).GetText();
    case 0x1908836b:
        return *(swapMouse ? LocString(0x6171f) : LocString(0x61720)).GetText();
    case 0x625af2f8:
        return *(swapMouse ? LocString(0x61722) : LocString(0x61721)).GetText();
    case 0x7174b5f8:
        return *(swapMouse ? LocString(0x61721) : LocString(0x61722)).GetText();
    case 0x7295cd60:
        return *g_clientExoApp->GetParty()->GetFirstNameString();
    case 0xcaad80ad:
        return *g_clientExoApp->GetParty()->GetLastNameString();
    case 0x8595d073:
        return g_clientExoApp->GetParty()->GetFullNameString();
    case 0x8473b14c:
        return *g_clientExoApp->GetParty()->GetDogNameString();
    default:
        return tag;
    }
}
