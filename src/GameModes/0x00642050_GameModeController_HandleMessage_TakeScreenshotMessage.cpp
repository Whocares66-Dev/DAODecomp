#include <windows.h>
#undef CreateDirectory
#include <time.h>

#include "GameModeController.h"
#include "TakeScreenshotMessage.h"
#include "ECBase/ECString.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/ImageTextInfo.h"
#include "LocString.h"
#include "SaveGame.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCParty.h"
#include "CCCreatureStats.h"
#include "DateTimeLocalization.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Renderer/ShaderParameter.h"

namespace ECFileAccess {
bool __cdecl CreateDirectory(const ECBase::ECString&, bool);
}

extern CClientExoApp* g_clientExoApp;
extern Eclipse::IGraphicsInternal* g_graphics;
extern const ECBase::ECString DAT_00C3478C;

static __forceinline ECBase::ECString& AsECString(const std::wstring& s) {
    return *reinterpret_cast<ECBase::ECString*>(const_cast<std::wstring*>(&s));
}

static __forceinline void SetLocalized(ECFileAccess::ImageTextInfo* info, const LocString& value,
                                       const ECBase::ECString& key) {
    ECBase::ECString& dest = info->entries[key];
    dest = *const_cast<LocString&>(value).GetText();
}

static __forceinline void SetText(ECFileAccess::ImageTextInfo* info, const ECBase::ECString& value,
                                  const ECBase::ECString& key) {
    info->entries[key] = value;
}

static __forceinline const ECBase::ECString& FindAlias(const ECBase::ECString& key) {
    return ECFileAccess::Aliases::Get()->Find(key);
}

// FUNCTION: 0x00642050
bool GameModeController::HandleMessage_TakeScreenshotMessage(const TakeScreenshotMessage& msg)
{
    unsigned event = 0;
    ECBase::ECString path(FindAlias(L"SCREENSHOTS_USER"));
    if (AsECString(msg.name40) == *LocString(0x615f3).GetText() ||
        AsECString(msg.name40) == *LocString(0x61bbc).GetText())
        path = FindAlias(L"SCREENSHOTS_STORY");
    else if (AsECString(msg.name40) == *LocString(0x615f2).GetText() ||
             AsECString(msg.name40) == *LocString(0x61bbb).GetText())
        path = FindAlias(L"SCREENSHOTS_ACHIEVEMENT");
    ECFileAccess::CreateDirectory(path, true);
    ECBase::ECString prefix(s_screenshotPrefix), hero("---"), heroClass(L""), folder;
    if (g_clientExoApp && g_clientExoApp->GetParty() && g_clientExoApp->saveGame) {
        CCCreature* creature =
            g_clientExoApp->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
        if (creature) {
            hero = *creature->nameAttribute.GetValueAddress()->GetText();
            if (creature->stats.Get())
                ECBase::ECString::Format(&heroClass, L"%d", creature->stats.Get()->GetClass());
        }
        SaveGame* saveGame = g_clientExoApp->saveGame;
        folder = saveGame->characterFolderName;
        if (AsECString(msg.name5c).size()) {
            const int id = AsECString(msg.name5c).WideToLong();
            if (id != 0) {
                event = AsECString(msg.name5c).WideToLong();
                if (event > 0 && folder.size())
                    prefix = folder;
            }
        }
    }
    SYSTEMTIME t;
    GetLocalTime(&t);
    ECBase::ECString full, filename;
    if (event > 0)
        ECBase::ECString::Format(&filename, L"%ls_%d%ls", prefix.c_str(), event,
                                 DAT_00C3478C.c_str());
    else
        ECBase::ECString::Format(&filename, L"%ls%04d%02d%02d%02d%02d%02d%03d%ls", prefix.c_str(),
                                 t.wYear, t.wMonth, t.wDay, t.wHour, t.wMinute, t.wSecond,
                                 t.wMilliseconds, DAT_00C3478C.c_str());
    ECBase::ECString::Format(&full, L"%ls%ls", path.c_str(), filename.c_str());
    ECBase::ECString date;
    __time64_t time;
    _time64(&time);
    DateTimeLocalization::FormatDate(time, &date);
    ECBase::ECString type(AsECString(msg.name40).empty() ? *LocString(0x615f4).GetText() : AsECString(msg.name40));
    float aspect = 0;
    if (g_graphics) {
        Graphics::ISceneInstance* scene = g_graphics->GetCurrentScene();
        if (scene) {
            Graphics::ICamera* camera = static_cast<Graphics::ICamera*>(scene->GetCamera());
            if (camera)
                aspect = camera->GetAspectRatio();
        }
    }
    ECFileAccess::ImageTextInfo* info = new ECFileAccess::ImageTextInfo(ECBase::ECString());
    info->entries[L"Hero"] = hero;
    info->entries[L"Date"] = date;
    info->entries[L"Type"] = type;
    SetLocalized(info, LocString(0x5d925), L"Status");
    info->entries[L"Description"] = AsECString(msg.name24);
    info->entries[L"Title"] = AsECString(msg.name8);
    info->entries[L"HeroClassID"] = heroClass;
    SetText(info, ECBase::ECString(aspect, (const wchar_t*)0), L"Aspect");
    Renderer::ShaderParameter param(full, 4, 0, Renderer::ShaderParameter::Vec4I(),
                                    (int)info, AsECString(msg.name40).size() != 0, -1);
    g_graphics->RequestScreenshot(&param, msg.flag4, msg.flag4);
    SaveGame* save;
    if (event > 0 && g_clientExoApp && (save = g_clientExoApp->saveGame))
        save->ForScript_LogStoryEvent(AsECString(msg.name5c).WideToLong(), &filename);
    return true;
}
