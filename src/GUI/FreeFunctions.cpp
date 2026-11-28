#include "SaveGame.h"
#include "Gff4/BlockRef.h"
#include "LocString.h"
#include "CClientOptions.h"
#include "CCParty.h"
#include "Eclipse/GroupedInputMappings.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include "C2DASource.h" // verified class header (tools/adopt.py)
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <xstring>
#include "CRules.h" // verified class header (tools/adopt.py)
#include "GUI/GUISystem.h"
#include "CClientExoApp.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"
#include "ECBase/ECDynArray.h"
#include "GUI/HighlightInfo.h"
#include "ECResMan/ResMan.h"

// From src/GUI/0x004CA960_Crc32.cpp
// Candidate for 0x004CA960 Crc32.

extern unsigned int g_crc32Table[256];

extern CClientOptions *g_ClientOptions;

extern GUI::ScaleformManager *g_scaleformManager;

template <> void std::vector<GUI::HighlightInfo *>::_Tidy() throw();
template <> ECBase::ECDynArray<GUI::HighlightInfo *>::ECDynArray(unsigned int);
template <>
ECBase::ECDynArray<GUI::HighlightInfo *> &ECBase::ECDynArray<GUI::HighlightInfo *>::operator=(
    const ECBase::ECDynArray<GUI::HighlightInfo *> &);

namespace CharGen
{
extern wchar_t *s_rimNames[2];
extern unsigned s_rimCount;
void ReleaseRims();
} // namespace CharGen

// FUNCTION: 0x004CA960
unsigned int Crc32(const unsigned char *data, unsigned int len)
{
    unsigned int crc = 0xffffffff;
    unsigned int i = 0;
    unsigned int n = len;
    if (n > 0)
    {
        do
        {
            unsigned int low = crc & 0xff;
            unsigned int idx = data[i] ^ low;
            crc = (crc >> 8) ^ g_crc32Table[idx];
            i = i + 1;
        } while (i < n);
    }
    return ~crc;
}

// From src/GUI/0x0051C580_Gui_Get2DACellAsString.cpp
// Candidate for 0x0051C580 Gui_Get2DACellAsString.

// FUNCTION: 0x0051C580
void Gui_Get2DACellAsString(C2DASource *table, ECBase::ECString *out, int row, int column)
{
    int type = -1;
    table->GetCellTypeByIndices(row, column, &type);
    if (type == 1)
    {
        int v = 0;
        table->GetIntByIndices(row, column, &v);
        out->IntToWide(v);
        return;
    }
    if (type == 2)
    {
        float f = 0.0f;
        table->GetFloatByIndices(row, column, &f);
        out->FloatToWide(f);
        return;
    }
    if (type == 3)
    {
        unsigned char b = 0;
        table->GetBoolByIndices(row, column, &b);
        out->IntToWide(b != 0);
        return;
    }
    if (type == 0 || type == 4)
    {
        table->GetStringByIndices(row, column, out);
    }
}

// From src/GUI/0x0051F110_ReplaceDesignerTags.cpp
// CRules embeds an abbreviated C2DASource declaration.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern CRules *g_rules;

ECBase::ECString ExpandDesignerTag(const ECBase::ECString &tag);

// Keep the character-search call out of line while inlining the public
// accessors below.
#pragma inline_depth(0)
__forceinline unsigned FindTagEnd(const ECBase::ECString *s, unsigned i)
{
    return s->find(L'>', i);
}

#pragma inline_depth(8)
// FUNCTION: 0x0051D620
ECBase::ECString __cdecl ExpandDesignerTag(const ECBase::ECString &tag)
{
    Eclipse::GroupedInputMappings *input = Eclipse::GroupedInputMappings::Get();
    if (!g_clientExoApp->GetParty())
    {
        return tag;
    }

    bool swapMouse = g_ClientOptions->swapMouseButtons.Get();

    switch (const_cast<ECBase::ECString &>(tag).Crc32())
    {
    case 0x3099b859:
        return *(ECBase::ECString *)input->GetKeyText(L"MoveCameraLeft");
    case 0x4cc64741:
        return *(ECBase::ECString *)input->GetKeyText(L"MoveCameraRight");
    case 0x90d8965e:
        return *(ECBase::ECString *)input->GetKeyText(L"ZoomIn");
    case 0x7df5ce9c:
        return *(ECBase::ECString *)input->GetKeyText(L"ZoomOut");
    case 0x1a7cdc63:
        return *(ECBase::ECString *)input->GetKeyText(L"RunCharacterForward");
    case 0x573560af:
        return *(ECBase::ECString *)input->GetKeyText(L"RunCharacterBackward");
    case 0xd036f9cd:
        return *(ECBase::ECString *)input->GetKeyText(L"RunCharacterRight");
    case 0x81036069:
        return *(ECBase::ECString *)input->GetKeyText(L"RunCharacterLeft");
    case 0x592ce0fd:
        return *(ECBase::ECString *)input->GetKeyText(L"TogglePause");
    case 0xc94b01fd:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleCharacterRecord");
    case 0x2022a75b:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleJournal");
    case 0x9cc1864e:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleInventory");
    case 0xc17f2f43:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleSkills");
    case 0xcb64b7e5:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleSpellsTalents");
    case 0xe20aece1:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleMap");
    case 0xe3822346:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleMainMenu");
    case 0xfe490e28:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleTactics");
    case 0xc98d7d59:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleFullPartySelect");
    case 0x1addb8d9:
        return *(ECBase::ECString *)input->GetKeyText(L"SelectPartyMember1");
    case 0x9c49ca77:
        return *(ECBase::ECString *)input->GetKeyText(L"SelectPartyMember2");
    case 0x571519d2:
        return *(ECBase::ECString *)input->GetKeyText(L"SelectPartyMember3");
    case 0x4a10296a:
        return *(ECBase::ECString *)input->GetKeyText(L"SelectPartyMember4");
    case 0x4e30bcd8:
        return *(ECBase::ECString *)input->GetKeyText(L"SwapWeaponSets");
    case 0x9520567d:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleRunWalk");
    case 0xcf740346:
        return *(ECBase::ECString *)input->GetKeyText(L"ToggleHoldParty");
    case 0xce4cb1b8:
        return *(ECBase::ECString *)input->GetKeyText(L"QuickSave");
    case 0xaec865a0:
        return *(ECBase::ECString *)input->GetKeyText(L"QuickLoad");
    case 0x07cc5686:
        return *(ECBase::ECString *)input->GetKeyText(L"HighlightObjects");
    case 0xdd2671d2:
        return *(ECBase::ECString *)input->GetKeyText(L"Screenshot");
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

// FUNCTION: 0x0051F110
void ReplaceDesignerTags(ECBase::ECString *param_1)
{
    ECBase::ECString *s = param_1;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = reinterpret_cast<C2DASource *>(store->FindTable(0x8f));
    if (table != 0)
    {
        ECBase::ECString a;
        ECBase::ECString b;
        // The game returns a signed row count from slot 0x14.
        typedef int(__thiscall * RowCount)(C2DASource *);
        int count = (*reinterpret_cast<RowCount **>(table))[0x14 / sizeof(RowCount)](table);
        for (int i = 0; i < count; ++i)
        {
            table->GetStringByIndices(i, 1, &a);
            table->GetStringByIndices(i, 2, &b);
            s->ReplaceAll(&a, &b);
        }
    }
    unsigned i = 0;
    if (i < s->size())
    {
        do
        {
            const wchar_t *ch;
            if (i <= s->size())
            {
                ch = &(*s)[i];
            }
            else
            {
                _ReadWriteBarrier();
                unsigned end = s->size();
                ch = &(*s)[end];
            }
            if (*ch == L'<')
            {
                unsigned j = FindTagEnd(s, i);
                if (j == (unsigned)-1)
                    break;
                ECBase::ECString tag = s->CheckedSubstring(i, j - i + 1);
                s->replace(i, tag.size(), ExpandDesignerTag(tag));
            }
            ++i;
        } while (i < s->size());
    }
}

// From src/GUI/0x007C9C40_GetFullMapScene.cpp
// Candidate for 0x007C9C40 GetFullMapScene. Check: python tools/daocheck.py
// <this file>

extern CClientExoApp *g_clientExoApp;

namespace GUI
{
// FUNCTION: 0x0068CC60
void InvokeConversationOnNPCLineFinished()
{
    GuiMovie *movie = g_scaleformManager->FindMovie("conversation");
    if (movie != 0)
    {
        GFxValue result;
        movie->Invoke("Conversation.OnNPCLineFinished", &result, 0, 0);
    }
}

} // namespace GUI

namespace GUI
{
// FUNCTION: 0x00726B80
void ResetDynArray(int, ECBase::ECDynArray<HighlightInfo *> *array)
{
    *array = ECBase::ECDynArray<HighlightInfo *>(0);
}

} // namespace GUI

// FUNCTION: 0x007B1880
void CharGen::ReleaseRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i)
    {
        ECResMan::Manager()->ReleaseRim(static_cast<const ECBase::ECString &>(s_rimNames[i]));
    }
}

// FUNCTION: 0x007C9C40
void *GetFullMapScene(void)
{
    return g_clientExoApp->guiSystem->Scene(0xf);
}

// From src/GUI/0x00A27970_SoftwareResample.cpp
// Candidate for 0x00A27970 SoftwareResample.

void __stdcall ResampleImage(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int mode);

namespace GUI
{
// FUNCTION: 0x007FEF20
bool HasSavedPlayerMorph()
{
    Gff4::BlockRef player = g_clientExoApp->saveGame->GetPlayerCharCharStruct();
    if (!player.block)
        return false;
    Gff4::BlockRef morph;
    player.GetStructFieldRef(&morph, 0x4236);
    if (!morph.block)
        return false;
    unsigned int count = morph.GetListCount();
    return count ? true : false;
}
} // namespace GUI

// FUNCTION: 0x00A27970
void __cdecl SoftwareResample(void *dst, int dstWidth, int dstHeight, int dstPitch, void *src, int srcWidth,
                              int srcHeight, int srcPitch, int bytesPerPixel)
{
    switch (bytesPerPixel)
    {
    case 1:
        ResampleImage((int)dst, dstWidth, dstHeight, dstPitch, (int)src, srcWidth, srcHeight, srcPitch, 3);
        return;
    case 3:
        ResampleImage((int)dst, dstWidth, dstHeight, dstPitch, (int)src, srcWidth, srcHeight, srcPitch, 2);
        return;
    case 4:
        ResampleImage((int)dst, dstWidth, dstHeight, dstPitch, (int)src, srcWidth, srcHeight, srcPitch, 1);
        return;
    }
}

// From src/GUI/0x0072B750_GUI_TournamentScoreboardEntry_TournamentScoreboardEntry.cpp
#include "GUI/TournamentScoreboardEntry.h"

// FUNCTION: 0x0072B750
GUI::TournamentScoreboardEntry::TournamentScoreboardEntry()
    : field58(ECBase::ECString()), field80(false), field90(false)
{
    AddNamedMember(L"Name", &field58);
    AddNamedMember(L"Defeated", &field80);
    AddNamedMember(L"IsPlayer", &field90);
}

// From src/GUI/0x007B2DF0_Online_UploadCharacterInfo.cpp
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "ECFileAccess/Aliases.h"
#include "EclipseGame.h"
#include "GUI/DragonAgeGUISystem.h"
#include "LockerUploadRequest.h"
#include "OnlineFeatures.h"
#include "PopupData.h"
#include "SaveGame.h"

extern CClientOptions *g_ClientOptions;

static __forceinline const ECBase::ECString &FindFileAlias(const ECBase::ECString &name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}

namespace Online
{

// FUNCTION: 0x007B2DF0
void UploadCharacterInfo(bool silent)
{
    SaveGame *saveGame;
    if ((!silent || g_ClientOptions == 0 || g_ClientOptions->autoUploadProfile.Get() != 0) &&
        (saveGame = g_clientExoApp->saveGame) != 0)
    {
        ECBase::ECString folder(saveGame->characterFolderName);
        LockerUploadRequest req1;
        req1.fileName = folder + L".xml";
        req1.description.Assign(L"");
        req1.resourceType = 0x835;
        req1.category = 2;
        req1.directory = FindFileAlias(L"PLAYERS").c_str() + folder;
        req1.silent = silent;
        bool queued = EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req1) >= 0;
        if (queued == true)
        {
            {
                LockerUploadRequest req2;
                req2.fileName = folder;
                req2.description.Assign(L"Character image");
                req2.resourceType = 0xce9;
                req2.category = 3;
                req2.directory = FindFileAlias(L"PLAYERS").c_str() + folder;
                req2.silent = silent;
                queued = EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req2) >= 0;
            }
            if (queued == true)
            {
                LockerUploadRequest req3;
                req3.fileName = folder + L"_portrait";
                req3.description.Assign(L"Character portrait");
                req3.resourceType = 0xce7;
                req3.category = 4;
                req3.directory = FindFileAlias(L"PLAYERS").c_str() + folder;
                req3.silent = silent;
                queued = EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req3) >= 0;
            }
        }
        if (!silent && !queued)
        {
            PopupData popup;
            popup.first.SetStringId(0x5cf9d);
            reinterpret_cast<unsigned char &>(popup.pad138) = queued;
            popup.locs28[0].SetStringId(0x4f76b);
            popup.slots[0].Assign(L"GUI.DialogBoxClosed");
            GUI::DragonAgeGUISystem *gui = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
            if (gui != 0)
            {
                gui->ShowPopup(&popup);
            }
        }
    }
}

} // namespace Online
