#include "GameModeLoading.h"
#include "GameModeLoadingState.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "CSAreaList.h"
#include "CCParty.h"
#include "CCPlayer.h"
#include "CCCreature.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "SaveGame.h"
#include "SaveLoadProxy.h"
#include "EC/WorldTimer.h"
#include "AIMaster.h"
#include "WorldDatabase.h"
#include "EclipseGame.h"
#include "AddInList.h"
#include "AddInsManager.h"
#include "OnlineFeatures.h"
#include "Renderer/ShaderParameter.h"
#include "Eclipse/IGraphics.h"
#include "GameModeController.h"
#include "CGameEffect.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "Stub.h"

extern CRules *g_rules;
extern Eclipse::IGraphics *g_graphics;

namespace ECFileAccess
{
bool __cdecl DeleteTree(const ECBase::ECString &path, bool a, bool b, bool c, bool d);
}

namespace Online
{
void __cdecl UploadCharacterInfo(bool silent);
}

// FUNCTION: 0x006C6520
void GameModeLoading::Worker(float dt)
{
    GameModeLoadingState *s = state;
    switch (s->saveStep)
    {
    case 1:
        if (g_clientExoApp->saveGame != 0)
        {
            g_clientExoApp->SetPaused(true, false);
            SaveLoadProxy *p = g_clientExoApp->saveLoadProxy;
            if (p != 0 && p->KeyFrameTimer(dt))
            {
                s->SetSaveStep(2);
            }
            updateLod = true;
        }
        break;
    case 2:
        if (!g_clientExoApp->saveGame->IsFileValid())
        {
            saveFailed = 1;
            g_clientExoApp->SetPaused(false, false);
            SetLoadKind(0);
            break;
        }
        if (!Stub::ReturnFalse() && EngineServices::Get() != 0)
        {
            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\GameModeLoading.cpp", 0x4cd, 0x16,
                       L"Saving - Start");
        }
        g_clientExoApp->GetModule()->WriteToSave();
        g_clientExoApp->GetModule()->areaList->PrepareSaveStructs();
        s->SetSaveStep(3);
        break;
    case 3:
        if (!g_clientExoApp->GetModule()->areaList->WriteNextAreaToSave())
        {
            s->SetSaveStep(4);
        }
        break;
    case 4:
        if (g_clientExoApp->GetParty() != 0)
        {
            g_clientExoApp->GetParty()->WriteToSave();
        }
        s->SetSaveStep(5);
        break;
    case 5:
        if (g_clientExoApp->player != 0)
        {
            if (s->saveKind == 3 && g_clientExoApp->GetParty() != 0)
            {
                CClientExoApp *app = g_clientExoApp;
                CCCreature *hero = app->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
                if (hero != 0)
                {
                    Math::Vector4f pos(hero->position.x, hero->position.y, hero->position.z);
                    Math::Vector4f ori(hero->orientation.x, hero->orientation.y, hero->orientation.z);
                    C2DASource *table = g_rules->gdaStore->FindTable(0x120);
                    if (table != 0)
                    {
                        Math::Vector4f p(0.0f, 0.0f, 0.0f);
                        table->GetFloatByRowId(1, 0xcf96218c, &p.x);
                        table->GetFloatByRowId(1, 0xd68d10cd, &p.y);
                        table->GetFloatByRowId(1, 0xfda0430e, &p.z);
                        hero->SetPosition(&p, false);
                        Math::Vector4f o(0.0f, 0.0f, 0.0f);
                        table->GetFloatByRowId(1, 0x256d749b, &o.x);
                        table->GetFloatByRowId(1, 0x3c7645da, &o.y);
                        table->GetFloatByRowId(1, 0x175b1619, &o.z);
                        hero->SetOrientation(&o.v);
                    }
                    g_clientExoApp->player->WriteToSave();
                    hero->SetPosition(&pos, false);
                    hero->SetOrientation(&ori.v);
                }
            }
            else
            {
                g_clientExoApp->player->WriteToSave();
            }
        }
        s->SetSaveStep(6);
        break;
    case 6: {
        Gff4::BlockRef root = g_clientExoApp->saveGame->GetRootStruct();
        WorldDatabase::Get()->WriteToSave(&root);
        s->SetSaveStep(7);
        break;
    }
    case 7: {
        Gff4::BlockRef game;
        g_clientExoApp->saveGame->GetGameStateStruct(&game);
        if (game.block != 0)
        {
            Gff4::BlockRef timer = game.GetStructField(0x413c);
            g_clientExoApp->worldTimer->Save(&timer);
            if (g_clientExoApp->aiMaster != 0)
            {
                Gff4::BlockRef ai = game.GetStructField(0x40fc);
                if (ai.block != 0)
                {
                    g_clientExoApp->aiMaster->WriteEventQueue(&ai);
                }
            }
            if (game.HasField(0x40f2))
            {
                game.SetInt32(0x40f2, &CGameEffect::s_nextEffectId);
            }
        }
        reinterpret_cast<AddInList *>(EclipseGame::Get()->GetAddInManager())->WriteToSave();
        s->SetSaveStep(8);
        break;
    }
    case 8:
        g_clientExoApp->saveGame->WriteMetadata(&s->saveName);
        s->SetSaveStep(9);
        break;
    case 9:
        if (!g_clientExoApp->saveGame->IsFileValid())
        {
            saveFailed = 1;
            g_clientExoApp->SetPaused(false, false);
            SetLoadKind(0);
        }
        else
        {
            int slot = s->saveSlot;
            int kind = s->saveKind;
            g_clientExoApp->saveGame->CreateSlotFolder(slot, kind);
            g_clientExoApp->saveLoadProxy->ChooseHero();
            {
                SaveGame *save = g_clientExoApp->saveGame;
                ECBase::ECString folder(static_cast<const ECBase::PoolString &>(
                    SaveGame::SlotFolder(save->characterFolderName, slot, kind)));
                if (!ECFileAccess::DeleteTree(folder + L"\\", true, false, true, true))
                {
                    g_clientExoApp->SetPaused(false, false);
                    SetLoadKind(0);
                    break;
                }
                save = g_clientExoApp->saveGame;
                save->Write(slot, kind, &s->saveName, &s->copyToPath);
                s->SetSaveStep(0);
            }
            s->SetSaveStep(10);
        }
        break;
    case 10: {
        int kind = s->saveKind;
        if (kind != 3)
        {
            int slot = s->saveSlot;
            SaveGame *save = g_clientExoApp->saveGame;
            SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
            ECBase::ECString path = proxy->ScreenshotPath(&save->characterFolderName, slot, kind, false);
            Renderer::ShaderParameter param(path.c_str(), 2, 1, Renderer::ShaderParameter::Vec4I(), 0, 1, -1);
            g_graphics->RequestScreenshot(&param, true, true);
        }
        s->SetSaveStep(11);
        break;
    }
    case 11:
        if (EclipseGame::Get() != 0)
        {
            EclipseGame::Get()->GetOnlineFeatures()->LoadOrCreateProfile();
            Online::UploadCharacterInfo(true);
            g_clientExoApp->saveGame->ExportStorySoFar(s->saveSlot, s->saveKind);
        }
        if (!Stub::ReturnFalse() && EngineServices::Get() != 0)
        {
            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\GameModeLoading.cpp", 0x586, 0x16,
                       L"Saving - End");
        }
        g_clientExoApp->SetPaused(false, false);
        SetLoadKind(1);
        break;
    default:
        SetLoadKind(0);
        g_clientExoApp->SetGameMode(g_clientExoApp->gameModeController->requestedFromMode, 0, 0);
        break;
    }
}
