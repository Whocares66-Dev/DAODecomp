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
        req1.name8 = folder + L".xml";
        req1.name40.Assign(L"");
        req1.unk5C = 0x835;
        req1.unk60 = 2;
        req1.name24 = FindFileAlias(L"PLAYERS").c_str() + folder;
        req1.unk66 = silent;
        bool queued = EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req1) >= 0;
        if (queued == true)
        {
            {
                LockerUploadRequest req2;
                req2.name8 = folder;
                req2.name40.Assign(L"Character image");
                req2.unk5C = 0xce9;
                req2.unk60 = 3;
                req2.name24 = FindFileAlias(L"PLAYERS").c_str() + folder;
                req2.unk66 = silent;
                queued = EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req2) >= 0;
            }
            if (queued == true)
            {
                LockerUploadRequest req3;
                req3.name8 = folder + L"_portrait";
                req3.name40.Assign(L"Character portrait");
                req3.unk5C = 0xce7;
                req3.unk60 = 4;
                req3.name24 = FindFileAlias(L"PLAYERS").c_str() + folder;
                req3.unk66 = silent;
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
