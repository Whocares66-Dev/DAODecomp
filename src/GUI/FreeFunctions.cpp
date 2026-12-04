#include "SaveGame.h"
#include "Gff4/BlockRef.h"
#include "LocString.h"
#include "CClientOptions.h"
#include "CCParty.h"
#include "Eclipse/GroupedInputMappings.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include "C2DASource.h"
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <xstring>
#include "CRules.h"
#include "GUI/GUISystem.h"
#include "CClientExoApp.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"
#include "ECBase/ECDynArray.h"
#include "GUI/HighlightInfo.h"
#include "ECResMan/ResMan.h"
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"
#include "GUI/TournamentScoreboardEntry.h"
#include "ECFileAccess/Aliases.h"
#include "EclipseGame.h"
#include "GUI/DragonAgeGUISystem.h"
#include "LockerUploadRequest.h"
#include "OnlineFeatures.h"
#include "PopupData.h"

// From src/GUI/0x004CA960_Crc32.cpp
// Candidate for 0x004CA960 Crc32.

extern const unsigned int g_crc32Table[256];

extern CClientOptions *g_ClientOptions;

extern GUI::ScaleformManager *g_scaleformManager;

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

// From src/GUI/0x0051F110_ReplaceDesignerTags.cpp
// CRules embeds an abbreviated C2DASource declaration.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern CRules *g_rules;

ECBase::ECString ExpandDesignerTag(const ECBase::ECString &tag);

__forceinline unsigned FindTagEnd(const ECBase::ECString *s, unsigned i)
{
    return s->find(L'>', i);
}

ECBase::ECString __cdecl ExpandDesignerTag(const ECBase::ECString &tag);

// From src/GUI/0x007C9C40_GetFullMapScene.cpp
// Candidate for 0x007C9C40 GetFullMapScene. Check: python tools/daocheck.py
// <this file>

extern CClientExoApp *g_clientExoApp;

namespace GUI
{
// FUNCTION: 0x007FEF20
bool HasSavedPlayerMorph()
{
    Gff4::BlockRef player = g_clientExoApp->saveGame->GetPlayerCharCharStruct();
    if (!player.block)
        return false;
    Gff4::BlockRef morph;
    player.GetStructFieldRef(&morph, Gff4::FieldId::SavegamePlayerMorph);
    if (!morph.block)
        return false;
    unsigned int count = morph.GetListCount();
    return count ? true : false;
}
} // namespace GUI

// From src/GUI/0x00A27970_SoftwareResample.cpp
// Candidate for 0x00A27970 SoftwareResample.

void __stdcall ResampleImage(unsigned char *dst, int dstWidth, int dstHeight, int dstPitch, const unsigned char *src,
                             int srcWidth, int srcHeight, int srcPitch, int mode);

// From src/GUI/0x0072B750_GUI_TournamentScoreboardEntry_TournamentScoreboardEntry.cpp

// From src/GUI/0x007B2DF0_Online_UploadCharacterInfo.cpp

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
            reinterpret_cast<unsigned char &>(popup.showInputBox) = queued;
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
