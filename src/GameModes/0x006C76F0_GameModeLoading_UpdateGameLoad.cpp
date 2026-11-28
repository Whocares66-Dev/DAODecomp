#include "Gff4/BlockRef.h"
#include <xmmintrin.h>
namespace Eclipse
{
// Leftover private view: this file still carries its own stand-ins for
// std/ECBase, so it cannot take the real header.
class IGraphicsInternal
{
  public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void SetLoadingScreenRendering(bool on);
};
} // namespace Eclipse
#include "ResRef.h" // verified class header (tools/adopt.py)
extern "C" unsigned long __stdcall GetTickCount();
namespace std
{
struct wstring
{
    wchar_t data[10];
    unsigned size, capacity;
    wstring();
    wstring(const wstring &);
    ~wstring();
    wstring &operator=(const wstring &);
};
} // namespace std
namespace ECBase
{
class ECString : public std::wstring
{
  public:
    ECString()
    {
    }
    ECString(const std::wstring &s) : std::wstring(s)
    {
    }
    using std::wstring::operator=;
    ECString *Assign(const wchar_t *);
};
template <class T> class ECDynArray
{
  public:
    unsigned GetCount();
};
} // namespace ECBase
namespace Gff4
{
struct StructReader
{
    void *image;
    unsigned imageSize, typeIndex;
    char *dataPtr;
    std::wstring ReadWStringById(unsigned, const std::wstring &);
};
} // namespace Gff4

class CResRef
{
  public:
    ResRef SetFromWString(const std::wstring &);
    int NotEqualsWString(const std::wstring &);
};
namespace Math
{
struct Vector4f
{
    union {
        struct
        {
            float x, y, z, w;
        };
        __m128 value;
    };
    Vector4f()
    {
        x = 0.0;
        y = 0.0;
        z = 0.0;
    }
    __forceinline Vector4f &operator=(const Vector4f &v)
    {
        value = v.value;
        return *this;
    }
};
} // namespace Math
class ArrivalPoint : public CResRef
{
  public:
    ResRef areaResRef;
    ECBase::ECString areaTag;
    std::wstring waypointTag;
    int flags7C;
    Math::Vector4f position, facing;
    ArrivalPoint(const ArrivalPoint &);
    ~ArrivalPoint();
    ArrivalPoint &operator=(const ArrivalPoint &);
};
class GameModeLoadingState
{
  public:
    int failCode;
    char pad[0x44];
    ECBase::ECString moduleName;
    int gameLoadStep;
    bool loadedFromSave;
    __forceinline bool IsLoadedFromSave() const
    {
        return loadedFromSave;
    }
    __forceinline const std::wstring &GetModuleName() const
    {
        return moduleName;
    }
    void SetGameLoadStep(int);
    void SetAreaStep(int);
};
class OnlineFeatures
{
  public:
    void SendOnlineTelemetry(int, int, const std::wstring *, int);
};
class GameClock
{
  public:
    virtual void vf0();
    virtual void vf4();
    virtual float GetDelta();
};
class EclipseGame
{
  public:
    char pad0[0xb4];
    GameClock *clock;
    char padB8[0x144 - 0xb8];
    std::wstring unk144;
    char pad160[0x17c - 0x160];
    std::wstring unk17C;
    char pad198[0x1e8 - 0x198];
    int unk1E8;
    static EclipseGame *Get();
    OnlineFeatures *GetOnlineFeatures();
    __forceinline GameClock *GetClock()
    {
        return clock;
    }
};
EclipseGame *FUN_00402CA0();
namespace EngineServices
{
int Get();
void *GetLog();
} // namespace EngineServices
namespace ECLog
{
void Log(void *, const wchar_t *, int, unsigned short, const wchar_t *, ...);
}
namespace Stub
{
bool ReturnFalse();
}
class WorldTimer
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void Load(Gff4::BlockRef *);
};
class IGUISystem
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void NoOp_24();
};
class CCParty
{
  public:
    void Load();
    void RestoreSelection();
};
class CCArea
{
  public:
    char pad[0x234];
    int loadingFromSave;
};
class CSAreaList
{
  public:
    struct Entry
    {
    };
    ECBase::ECDynArray<Entry> entries;
    CCArea *GetAreaByIndex(int);
    CCArea *GetAreaById(unsigned);
    int ReadAreas(int);
};
namespace SmartData
{
class Attribute
{
  public:
    unsigned Get();
};
} // namespace SmartData
class CCModule
{
  public:
    int unk0;
    SmartData::Attribute field4;
    char pad8[0xd0 - 8];
    ArrivalPoint arrivalPoint;
    char pad170[0x2cc - 0x170];
    CSAreaList *areaList;
    char pad2D0[0x4b0 - 0x2d0];
    CCModule(std::wstring);
    int Load();
    int LoadAreas();
    int OnGameLoaded();
    void OpenCampaignCif(const std::wstring &);
    Gff4::StructReader GetAreaRowByTag(std::wstring);
    void CreateAreaList(ArrivalPoint *);
    void DropAreaList();
};
class RIMTree;
class RIMTreeManager
{
  public:
    int unk0, unk4;
    RIMTree *rootTree;
    bool Update(float);
};
class ModuleResourceManager : public RIMTreeManager
{
  public:
    void LoadModuleResources(std::wstring, int, bool, bool);
    bool SetCurrentTree(const std::wstring &);
};
class SaveGame
{
  public:
    char ParseData();
    Gff4::BlockRef GetRootStruct();
    Gff4::BlockRef GetGameStateStruct();
    Gff4::BlockRef GetPlayerCharCharStruct();
    Gff4::BlockRef GetPartyListStruct();
};
class CCPlayer
{
  public:
    void ResetPlayTime();
    void *CreateParty(unsigned);
    int LoadFromSavegame(void *);
    unsigned GetControlledCreatureAreaId();
};
class AIMaster
{
  public:
    void Update(unsigned char);
    void Load(Gff4::BlockRef *);
};
class CClientExoApp
{
  public:
    char pad0[0xc0];
    ModuleResourceManager *moduleResourceManager;
    char padC4[0xd0 - 0xc4];
    CCPlayer *player;
    WorldTimer *worldTimer;
    char padD8[0x14c - 0xd8];
    SaveGame *saveGame;
    char pad150[8];
    IGUISystem *guiSystem;
    char pad15C[0x1ac - 0x15c];
    AIMaster *aiMaster;
    char pad1B0[0x2b8 - 0x1b0];
    unsigned moduleId;
    CCModule *GetModule();
    CCParty *GetParty();
    void SetPaused(bool, bool);
    void UnloadModule();
    void DeleteSaveGame();
    void ResetTimeScale();
    void NewSaveGame();
    void LoadModuleResources(const std::wstring &);
};
extern CClientExoApp *g_clientExoApp;
extern Eclipse::IGraphicsInternal *g_graphics;
extern std::wstring g_emptyString;
class CTlkTable
{
  public:
    void SetGender(bool);
};
extern CTlkTable *g_tlkTable;
extern const bool DAT_00AF1110, DAT_00AF1111;
#include "CGameEffect.h"

class SoundManager
{
  public:
    static SoundManager *Get();
    void SyncProjects();
};
class WorldDatabase
{
  public:
    static WorldDatabase *Get();
    void Reset(bool);
    void ReadFromSave(Gff4::BlockRef *);
};
namespace EC
{
namespace Cutscene
{
char ReadAreaTagAndLodPosition(void *, std::wstring *, Math::Vector4f *);
}
} // namespace EC
class GameMode
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual bool SetLoadKind(unsigned short);
    char pad[0x80];
};
class GameModeLoading : public GameMode
{
  public:
    unsigned short loadKind;
    char pad1[0xa];
    ArrivalPoint arrivalPoint;
    GameModeLoadingState *state;
    int field134, field138, field13c, field140, field144;
    bool interruptible;
    char field149, saveFailed, updateLod;
    int screen;
    void UpdateGameLoad();
    void ReleaseGraphicsCaches();
    void FailLoad(int);
    void SwitchToArrivalArea();
    bool IsAnyObjectLoading();
    void PlaceParty();
    void SetScreen(int);
};
// FUNCTION: 0x006C76F0
void GameModeLoading::UpdateGameLoad()
{
    GameModeLoadingState *s = state;
    CCModule *module = g_clientExoApp->GetModule();
    int result = s->failCode;
    if (result)
    {
        FailLoad(result);
        return;
    }
    switch (s->gameLoadStep)
    {
    case 0:
        return;
    case 1:
        if (!Stub::ReturnFalse() && EngineServices::Get())
            ECLog::Log(EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x27f, 0x16, L"Loading - Start");
        ReleaseGraphicsCaches();
        field13c = 2;
        field140 = GetTickCount();
        g_clientExoApp->SetPaused(true, false);
        saveFailed = 0;
        FUN_00402CA0()->unk1E8 = 1;
        if (EclipseGame::Get())
        {
            ECBase::ECString name(state->GetModuleName());
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'MMOD', &name, 0);
            if (loadKind == 8)
            {
                ((ECBase::ECString &)name).Assign(L"");
                EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'MPTR', &name, 0);
            }
        }
        {
            CCPlayer *player = g_clientExoApp->player;
            if (player)
                player->ResetPlayTime();
        }
        s->SetGameLoadStep(2);
        break;
    case 2:
        g_graphics->SetLoadingScreenRendering(true);
        s->SetGameLoadStep(3);
        break;
    case 3:
        g_clientExoApp->UnloadModule();
        ReleaseGraphicsCaches();
        if (!s->loadedFromSave)
            g_clientExoApp->DeleteSaveGame();
        s->SetGameLoadStep(4);
        break;
    case 4:
        WorldDatabase::Get()->Reset(true);
        s->SetGameLoadStep(5);
        break;
    case 5: {
        if (s->loadedFromSave && !g_clientExoApp->saveGame->ParseData())
        {
            FailLoad(0x21);
            break;
        }
        g_clientExoApp->ResetTimeScale();
        if (s->loadedFromSave)
        {
            Gff4::BlockRef root = g_clientExoApp->saveGame->GetRootStruct();
            WorldDatabase::Get()->ReadFromSave(&root);
            Gff4::BlockRef game = g_clientExoApp->saveGame->GetGameStateStruct();
            if (game.block)
            {
                __declspec(align(16)) Gff4::BlockRef timer = game.GetStructField(0x413c);
                if (game.block)
                    g_clientExoApp->worldTimer->Load(&timer);
                if (!game.IsFieldUnset(0x40f2))
                    CGameEffect::s_nextEffectId = game.GetRawDword(0x40f2, (unsigned *)&CGameEffect::s_nextEffectId);
                else
                    CGameEffect::s_nextEffectId = 1;
            }
        }
        else
            CGameEffect::s_nextEffectId = 1;
        s->SetGameLoadStep(6);
        break;
    }
    case 6: {
        ModuleResourceManager *resources = g_clientExoApp->moduleResourceManager;
        resources->LoadModuleResources(state->GetModuleName(), 0, true, true);
        g_clientExoApp->LoadModuleResources(state->GetModuleName());
        SoundManager::Get()->SyncProjects();
        s->SetGameLoadStep(7);
        break;
    }
    case 7:
        module = new CCModule(state->GetModuleName());
        g_clientExoApp->moduleId = module->field4.Get();
        module->OpenCampaignCif(state->GetModuleName());
        s->SetGameLoadStep(8);
        break;
    case 8: {
        bool female = false;
        if (s->loadedFromSave && g_clientExoApp && g_clientExoApp->saveGame)
        {
            Gff4::BlockRef pc = g_clientExoApp->saveGame->GetPlayerCharCharStruct();
            if (pc.block)
            {
                Gff4::BlockRef appearance = pc.GetStructField(0x3fc0);
                if (appearance.block)
                {
                    unsigned char def = 1;
                    if (appearance.GetUInt8(0x3fc2, &def) == 2)
                        female = true;
                }
            }
        }
        if (female)
            g_tlkTable->SetGender(DAT_00AF1111);
        else
            g_tlkTable->SetGender(DAT_00AF1110);
        int result = module->Load();
        if (result)
            FailLoad(result);
        else
            s->SetGameLoadStep(9);
        break;
    }
    case 9: {
        field149 = 0;
        if (!s->IsLoadedFromSave())
        {
            if (FUN_00402CA0()->unk144.size)
            {
                std::wstring tag;
                Math::Vector4f position;
                EclipseGame *game = FUN_00402CA0();
                if (EC::Cutscene::ReadAreaTagAndLodPosition(&game->unk144, &tag, &position))
                {
                    Gff4::StructReader row = module->GetAreaRowByTag(tag);
                    std::wstring res = row.ReadWStringById(0xcdd, std::wstring());
                    if (res.size)
                    {
                        ArrivalPoint point(module->arrivalPoint);
                        point.SetFromWString(res);
                        point.areaTag = tag;
                        point.position = position;
                        point.waypointTag = g_emptyString;
                        module->arrivalPoint = point;
                    }
                }
                field149 = 1;
            }
            if (FUN_00402CA0()->unk17C.size)
            {
                std::wstring tag(FUN_00402CA0()->unk17C);
                __declspec(align(16)) Gff4::StructReader row = module->GetAreaRowByTag(tag);
                std::wstring res = row.ReadWStringById(0xcdd, std::wstring());
                if (res.size)
                {
                    ArrivalPoint point(module->arrivalPoint);
                    point.SetFromWString(res);
                    point.areaTag = tag;
                    point.waypointTag = g_emptyString;
                    module->arrivalPoint = point;
                }
                field149 = 1;
            }
        }
        arrivalPoint = module->arrivalPoint;
        s->SetGameLoadStep(10);
        break;
    }
    case 10: {
        unsigned id = -1;
        if (s->loadedFromSave)
        {
            __declspec(align(16)) Gff4::BlockRef party = g_clientExoApp->saveGame->GetPartyListStruct();
            unsigned def = 0;
            id = party.GetRawDword(0x17, &def);
        }
        g_clientExoApp->player->CreateParty(id);
        s->SetGameLoadStep(11);
        break;
    }
    case 11:
        if (!g_clientExoApp->player->LoadFromSavegame(0))
            FailLoad(0x23);
        else
            s->SetGameLoadStep(12);
        break;
    case 12:
        if (!s->loadedFromSave)
            g_clientExoApp->NewSaveGame();
        if (!field149 && !s->loadedFromSave)
        {
            interruptible = true;
            g_clientExoApp->aiMaster->Update(0);
        }
        s->SetGameLoadStep(13);
        break;
    case 13: {
        interruptible = false;
        if (screen == 0x21)
            SetScreen(14);
        __declspec(align(16)) Gff4::StructReader row = module->GetAreaRowByTag(arrivalPoint.areaTag);
        if (row.dataPtr)
        {
            {
                std::wstring res = row.ReadWStringById(0xcdd, std::wstring());
                if (arrivalPoint.NotEqualsWString(res))
                {
                    arrivalPoint.SetFromWString(res);
                    CCModule *loadedModule = g_clientExoApp->GetModule();
                    loadedModule->arrivalPoint = arrivalPoint;
                }
            }
            g_clientExoApp->GetModule()->CreateAreaList(&arrivalPoint);
            CSAreaList *areas = g_clientExoApp->GetModule()->areaList;
            if (!areas->ReadAreas(1))
                g_clientExoApp->GetModule()->DropAreaList();
            else
            {
                s->SetGameLoadStep(14);
                break;
            }
        }
        FailLoad(0x12);
        break;
    }
    case 14: {
        ModuleResourceManager *m = g_clientExoApp->moduleResourceManager;
        if (m->rootTree)
        {
            m->SetCurrentTree(arrivalPoint.areaTag);
            s->SetGameLoadStep(15);
        }
        else
            goto resetStep;
        break;
    }
    case 15: {
        ModuleResourceManager *m = g_clientExoApp->moduleResourceManager;
        if (m->rootTree)
        {
            float dt = FUN_00402CA0()->GetClock()->GetDelta();
            if (m->Update(dt) == true)
                s->SetGameLoadStep(16);
        }
        else
            goto resetStep;
        break;
    }
    resetStep:
        s->SetGameLoadStep(0);
        break;
    case 16:
        if (s->loadedFromSave)
            g_clientExoApp->GetParty()->Load();
        s->SetGameLoadStep(17);
        break;
    case 17: {
        int result = module->LoadAreas();
        if (result == 1)
        {
            ReleaseGraphicsCaches();
            s->SetGameLoadStep(18);
        }
        else if (result)
            FailLoad(result);
        break;
    }
    case 18:
        if (s->loadedFromSave)
        {
            Gff4::BlockRef game = g_clientExoApp->saveGame->GetGameStateStruct();
            if (game.block)
            {
                Gff4::BlockRef ai = game.GetStructField(0x40fc);
                g_clientExoApp->aiMaster->Load(&ai);
            }
        }
        s->SetGameLoadStep(19);
        break;
    case 19:
        SwitchToArrivalArea();
        s->SetGameLoadStep(20);
        break;
    case 20:
        if (!IsAnyObjectLoading())
        {
            result = module->OnGameLoaded();
            if (result)
            {
                FailLoad(result);
                return;
            }
            else
                s->SetGameLoadStep(21);
        }
        break;
    case 21:
        PlaceParty();
        g_clientExoApp->GetParty()->RestoreSelection();
        s->SetGameLoadStep(22);
        break;
    case 22: {
        CSAreaList *list = g_clientExoApp->GetModule()->areaList;
        int count = list->entries.GetCount();
        for (int i = 0; i < count; ++i)
        {
            CCArea *area = list->GetAreaByIndex(i);
            if (area)
                area->loadingFromSave = 0;
        }
        s->SetGameLoadStep(23);
        break;
    }
    case 23: {
        CSAreaList *list = g_clientExoApp->GetModule()->areaList;
        list->GetAreaById(g_clientExoApp->player->GetControlledCreatureAreaId());
        arrivalPoint.areaTag.Assign(L"");
        s->SetAreaStep(1);
        SetLoadKind(6);
        g_graphics->SetLoadingScreenRendering(false);
        g_clientExoApp->guiSystem->NoOp_24();
        ReleaseGraphicsCaches();
        g_clientExoApp->SetPaused(false, false);
        if (!Stub::ReturnFalse() && EngineServices::Get())
            ECLog::Log(EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x492, 0x16, L"Loading - End");
        break;
    }
    }
}
