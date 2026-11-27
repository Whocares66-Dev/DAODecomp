#include "AddInsManager.h"
#include "CRules.h"
#include "GdaStore.h"
#include "CClientOptions.h"
#include "CTlkTable.h"
#include "ECFileAccess/Aliases.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "CClientExoApp.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "Stub.h"

extern CRules* g_rules;
extern CClientOptions* g_ClientOptions;
extern CTlkTable* g_tlkTable;
extern CClientExoApp* g_clientExoApp;

static __forceinline void ReplaceAllStr(ECBase::ECString& s, const ECBase::ECString& from, const ECBase::ECString& to)
{
    s.ReplaceAll(const_cast<ECBase::ECString*>(&from), const_cast<ECBase::ECString*>(&to));
}

static __forceinline const ECBase::ECString& FindAlias(const ECBase::ECString& name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}

// FUNCTION: 0x005F4610
bool AddInsManager::ApplyChanges()
{
    if (g_rules != 0) {
        GdaStore* store = g_rules->gdaStore;
        if (store != 0) {
            store->DeleteIndexedTables();
        }
    }

    if (g_ClientOptions != 0) {
        SetTextureQualitySources(g_ClientOptions->texturePack.Get());
    }

    ECBase::ECString locale(*g_ClientOptions->attr118.GetValueAddress());
    ECBase::ECString coreStr(L"core");
    int priority = 9000;

    for (int i = (int)InlineSize() - 1; i >= 0; priority -= 7, --i) {
        if ((*this)[i].b16c) {
            (*this)[i].b16c = 0;

            ECBase::ECString name((*this)[i].w1c);
            ReplaceAllStr(name, " ", "");
            ECBase::ECString coreName = name + L"_c";

            if ((*this)[i].field15d && (*this)[i].b177 &&
                (((*this)[i].b15e && ((AddInRecord*)At(i))->b15f) || !(*this)[i].b15e)) {
                if (!Stub::ReturnFalse() && EngineServices::Get()) {
                    ECBase::ECString* uid = &((AddInRecord*)At(i))->w1c;
                    ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\AddInsManager.cpp", 206, 0x2e, L"Enabled AddIn: %s.", uid->c_str());
                }

                if (!((AddInRecord*)At(i))->b175) {
                    switch (((AddInRecord*)At(i))->pad150) {
                    case 0:
                        ReleaseFolderSource(((AddInRecord*)At(i))->w1c);
                        AddFolderSource(((AddInRecord*)At(i))->w1c, ((AddInRecord*)At(i))->w1c + L"\\", priority, true);
                        g_tlkTable->LoadTables(coreName);
                        break;
                    case 1:
                    case 2:
                        AddFolderSource(((AddInRecord*)At(i))->w1c, coreStr + FindAlias("CAMP_DATA"), priority, true);
                        AddFolderSource(((AddInRecord*)At(i))->w1c, coreStr + FindAlias("CAMP_ENV"), priority, true);
                        AddFolderSource(((AddInRecord*)At(i))->w1c, coreStr + FindAlias("CAMP_AUDIO_SOUND"), priority - 1, true);
                        AddFolderSource(((AddInRecord*)At(i))->w1c, coreStr + FindAlias("CAMP_AUDIO_VO"), priority - 2, true);
                        AddFolderSource(((AddInRecord*)At(i))->w1c, coreStr + FindAlias("CAMP_LOCALE") + locale + L"\\", priority - 4, true);
                        AddFolderSource(((AddInRecord*)At(i))->w1c, coreStr + FindAlias("CAMP_PATCH"), priority - 5, true);
                        AddFolderSource(((AddInRecord*)At(i))->w1c, coreStr + FindAlias("CAMP_OVERRIDE"), priority - 6, true);
                        g_tlkTable->LoadTables(coreName);
                        break;
                    default:
                        break;
                    }
                    ((AddInRecord*)At(i))->b175 = 1;
                }
            } else {
                if (!Stub::ReturnFalse() && EngineServices::Get()) {
                    ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\AddInsManager.cpp", 245, 0x2e, L"Disabled AddIn: %s.", (*this)[i].w1c.c_str());
                }

                switch ((*this)[i].pad150) {
                case 0:
                    if ((*this)[i].b175) {
                        g_tlkTable->UnloadFile(coreName);
                        ReleaseFolderSource((*this)[i].w1c);
                        AddFolderSource((*this)[i].w1c, (*this)[i].w1c + L"\\", priority, false);
                        (*this)[i].b175 = 0;
                    }
                    break;
                case 1:
                case 2:
                    ((AddInRecord*)At(i))->i164--;
                    if (((AddInRecord*)At(i))->i164 <= 0) {
                        ((AddInRecord*)At(i))->i164 = 0;
                        g_tlkTable->UnloadFile(name);
                    }

                    if (((AddInRecord*)At(i))->b175) {
                        g_tlkTable->UnloadFile(coreName);
                        ECBase::ECString corePath = ((AddInRecord*)At(i))->w1c + L"\\" + "core";
                        ReleaseFolderSource(corePath + FindAlias("CAMP_OVERRIDE"));
                        ReleaseFolderSource(corePath + FindAlias("CAMP_PATCH"));
                        ReleaseFolderSource(corePath + FindAlias("CAMP_LOCALE") + locale + L"\\");
                        ReleaseFolderSource(corePath + FindAlias("CAMP_AUDIO_VO"));
                        ReleaseFolderSource(corePath + FindAlias("CAMP_AUDIO_SOUND"));
                        ReleaseFolderSource(corePath + FindAlias("CAMP_ENV"));
                        ReleaseFolderSource(corePath + FindAlias("CAMP_DATA"));
                        ((AddInRecord*)At(i))->b175 = 0;
                    }

                    if (((AddInRecord*)At(i))->b176) {
                        ECBase::ECString modPath = ((AddInRecord*)At(i))->w1c + L"\\" + "module";
                        ReleaseFolderSource(modPath + FindAlias("CAMP_OVERRIDE"));
                        ReleaseFolderSource(modPath + FindAlias("CAMP_PATCH"));
                        ReleaseFolderSource(modPath + FindAlias("CAMP_LOCALE") + locale + L"\\");
                        ReleaseFolderSource(modPath + FindAlias("CAMP_AUDIO_VO"));
                        ReleaseFolderSource(modPath + FindAlias("CAMP_AUDIO_SOUND"));
                        ReleaseFolderSource(modPath + FindAlias("CAMP_ENV"));
                        ReleaseFolderSource(modPath + FindAlias("CAMP_DATA"));
                        ReleaseFolderSource(modPath + L"\\");
                        ((AddInRecord*)At(i))->b176 = 0;
                    }
                    break;
                default:
                    break;
                }
            }
        }
    }

    if (g_rules != 0) {
        GdaStore* store = g_rules->gdaStore;
        if (store != 0) {
            store->Load();
            if (EclipseGame::Get() != 0) {
                EclipseGame::Get()->GetOnlineFeatures()->InitializeOfflineAchievements();
            }
        }
    }

    if (g_clientExoApp != 0) {
        g_clientExoApp->moduleInfos.GetValueAddress()->DeleteAll(false);
        CClientExoApp* app = g_clientExoApp;
        app->RefreshModuleInfoList(app->moduleInfos.GetValueAddress());
        g_clientExoApp->moduleInfos.NotifyObservers();
    }

    return true;
}
