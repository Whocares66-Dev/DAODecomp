#include "PCH/GamePCH.h"
#include "FloatyLayer.h"
#include "CClientExoApp.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "Floaty.h"
#include "StatsFloaty.h"
#include "MessageFloaty.h"
#include "IconFloaty.h"
#include "DebugWorldSpaceTextFloaty.h"
#include "CRoom.h"
#include "CameraControllerExplore.h"
#include "GameModeController.h"
#include "CreatureProperty.h"
#include "World.h"

#include "OffscreenIndicatorFloaty.h"
#include "CCCreature.h"
#include "SubActionProgress.h"
#include "Game/ScriptConstants.h"

extern Eclipse::IGraphicsInternal *g_graphics;

extern CClientExoApp *g_clientExoApp;

extern GUI::ScaleformManager *g_scaleformManager;

ECBase::ECString g_floatyLayerMovieName(L"FloatyLayer");
// Startup-constructed movie name immediately following g_floatyLayerMovieName (0x00C372B8; init 0x00AD2640, atexit
// 0x00AD7B50).
static ECBase::ECString s_floatyDataMovieName(L"FloatyData");

ECBase::ECDynArray<unsigned int> g_floatyBatchCreateIDs(0);

ECBase::ECDynArray<int> g_floatyBatchCreateSymbolIDs(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchDestroyIDs(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchShowIDs(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchHideIDs(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateMessageIDs(0);

ECBase::ECDynArray<ECBase::ECString> g_floatyBatchUpdateMessageStrings(0);

ECBase::ECDynArray<int> g_floatyBatchUpdateMessageStyles(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateMessageColours(0);

ECBase::ECDynArray<float> g_floatyBatchUpdateMessageDurations(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateStatsIDs(0);

ECBase::ECDynArray<int> g_floatyBatchUpdateStatsFlags(0);

ECBase::ECDynArray<ECBase::ECString> g_floatyBatchUpdateStatsNames(0);

ECBase::ECDynArray<int> g_floatyBatchUpdateStatsCurrentHealths(0);

ECBase::ECDynArray<int> g_floatyBatchUpdateStatsTotalHealths(0);

ECBase::ECDynArray<int> g_floatyBatchUpdateStatsRanks(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateIconIDs(0);

ECBase::ECDynArray<ECBase::ECString> g_floatyBatchUpdateIconNames(0);

ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateOffscreenIDs(0);

ECBase::ECDynArray<long> g_floatyBatchUpdateOffscreenTypes(0);

ECBase::ECDynArray<long> g_floatyBatchUpdateOffscreenXs(0);

ECBase::ECDynArray<long> g_floatyBatchUpdateOffscreenYs(0);

// Non-GUI COMDAT stray (GOG copy lives in src/Rendering/ObjectNodeLight.cpp):
// FUNCTION: 0x0053CC40 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::ExternalStorage,SmartData::ObserverNotification>::Get

// FUNCTION: 0x00764500
bool Vector3::NotEquals3(void *other)
{
    Vector3 *o = static_cast<Vector3 *>(other);
    int eq;
    if (x == o->x && y == o->y && z == o->z)
        eq = 1;
    else
        eq = 0;
    return !(unsigned char)eq;
}

// From src/GUI/0x00764550_Floaty_Floaty.cpp
// FUNCTION: 0x00764550
Floaty::Floaty() : poolKind(0)
{
}

// From src/GUI/0x00764570_Floaty_Floaty.cpp
// FUNCTION: 0x00764570
Floaty::~Floaty() throw()
{
}

// From src/GUI/0x00764580_Floaty_Init.cpp
// FUNCTION: 0x00764580
void Floaty::Init(bool announce, void *obj, unsigned int id)
{
    secondsRemaining = -1.0f;
    targetObject = obj;
    floatyId = id;
    visible = false;
    pendingRemoval = false;
    stagePositionChanged = false;
    useFixedWorldPosition = false;
    lastStackOffset = 0;
    ClearStagePositionAndDistance();
}

// A no-op in the base: the linker folded it with Graphics::GraphicsDriver::GetClearColor (0x0041D430).
void Floaty::SetMessage(ECBase::ECString *text, int style, unsigned int colour, float duration)
{
}

// From src/GUI/0x007645C0_StatsFloaty_StatsFloaty.cpp
// FUNCTION: 0x007645C0
StatsFloaty::StatsFloaty()
{
}

// From src/GUI/0x007645D0_StatsFloaty_IsKind.cpp
// FUNCTION: 0x007645D0
bool StatsFloaty::IsKind(int kind)
{
    return kind == 1;
}

// From src/GUI/0x007645E0_MessageFloaty_MessageFloaty.cpp
// FUNCTION: 0x007645E0
MessageFloaty::MessageFloaty()
{
}

// From src/GUI/0x007645F0_MessageFloaty_IsKind.cpp
// FUNCTION: 0x007645F0
bool MessageFloaty::IsKind(int kind)
{
    return kind == 2;
}

// From src/GUI/0x00764600_MessageFloaty_HasStyle.cpp
// FUNCTION: 0x00764600
bool MessageFloaty::HasStyle(int style)
{
    return style == messageStyle;
}

// From src/GUI/0x00764610_IconFloaty_IconFloaty.cpp
// FUNCTION: 0x00764610
IconFloaty::IconFloaty()
{
}

// From src/GUI/0x00764620_IconFloaty_IsKind.cpp
// FUNCTION: 0x00764620
bool IconFloaty::IsKind(int kind)
{
    return kind == 3;
}

// From src/GUI/0x00764630_ActionBarFloaty_ActionBarFloaty.cpp
// FUNCTION: 0x00764630
ActionBarFloaty::ActionBarFloaty() : Floaty()
{
}

// From src/GUI/0x00764640_ActionBarFloaty_IsKind.cpp
// FUNCTION: 0x00764640
bool ActionBarFloaty::IsKind(int kind)
{
    return kind == 4;
}

// From src/GUI/0x00764650_OffscreenIndicatorFloaty_OffscreenIndicatorFloaty.cpp
// FUNCTION: 0x00764650
OffscreenIndicatorFloaty::OffscreenIndicatorFloaty() : Floaty()
{
}

// From src/GUI/0x00764660_OffscreenIndicatorFloaty_IsKind.cpp
// FUNCTION: 0x00764660
bool OffscreenIndicatorFloaty::IsKind(int kind)
{
    return kind == 5;
}

// FUNCTION: 0x00764670
DebugWorldSpaceTextFloaty::DebugWorldSpaceTextFloaty() : worldPosition(0.0f, 0.0f, 0.0f)
{
}

// FUNCTION: 0x007646E0
bool DebugWorldSpaceTextFloaty::IsKind(int kind)
{
    return kind == 6;
}

class __declspec(novtable) DebugWorldSpaceTextFloaty;

// FUNCTION: 0x007646F0
DebugWorldSpaceTextFloaty::~DebugWorldSpaceTextFloaty()
{
}

// From src/GUI/0x00764760_OffscreenIndicatorFloaty_OnSignalDamage.cpp
// FUNCTION: 0x00764760
void OffscreenIndicatorFloaty::OnSignalDamage(void *creature)
{
    static float s_damageHighlightSeconds = 2.0f;
    if (static_cast<CCCreature *>(creature)->isHostile.Get())
    {
        this->secondsRemaining = s_damageHighlightSeconds;
    }
}

// From src/GUI/0x007647B0_Floaty_QueueCreate.cpp
// FUNCTION: 0x007647B0
void Floaty::QueueCreate(int symbolId)
{
    g_floatyBatchCreateIDs.push_back(floatyId);
    g_floatyBatchCreateSymbolIDs.push_back(symbolId);
}

// From src/GUI/0x007647D0_Floaty_QueueDestroy.cpp
// FUNCTION: 0x007647D0
void Floaty::QueueDestroy()
{
    g_floatyBatchDestroyIDs.push_back(floatyId);
}

// From src/GUI/0x007647E0_Floaty_Show.cpp
// FUNCTION: 0x007647E0
void Floaty::Show()
{
    visible = true;
    g_floatyBatchShowIDs.push_back(floatyId);
}

// From src/GUI/0x00764800_Floaty_Hide.cpp
// FUNCTION: 0x00764800
void Floaty::Hide()
{
    visible = false;
    g_floatyBatchHideIDs.push_back(floatyId);
}

// From src/GUI/0x00764820_Floaty_Update.cpp
// FUNCTION: 0x00764820
void Floaty::Update(float dt)
{
    stagePositionChanged = false;
    if (secondsRemaining > 0.0f)
    {
        float t = secondsRemaining - dt;
        secondsRemaining = t;
        if (t < 0.0f)
        {
            pendingRemoval = true;
            return;
        }
    }
    Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    if (useFixedWorldPosition)
    {
        pos.v = fixedWorldPosition.simd;
    }
    else
    {
        CCObject *obj = static_cast<CCObject *>(targetObject);
        pos.v = obj->position.v;
        pos.z = (float)(obj->GetHeight(false) + 0.10000000149011612 + pos.z);
    }
    Vector3 stage;
    stage.x = 0.0f;
    stage.y = 0.0f;
    bool onScreen = false;
    bool unobstructed = false;
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    Graphics::ICamera *camera = scene->GetCamera();
    if (camera != 0)
    {
        FloatyLayer::Get()->WorldToStage(&pos.x, &stage.x, &stage.y, &onScreen);
        if (onScreen)
        {
            if (IsKind(1) || IsKind(2))
            {
                unobstructed = true;
            }
            else
            {
                CRoom *room = static_cast<CCObject *>(targetObject)->room;
                if (room == 0 || room->seenState == 1)
                {
                    Math::Vector4f cameraPosition;
                    cameraPosition.x = 0.0f;
                    cameraPosition.y = 0.0f;
                    cameraPosition.z = 0.0f;
                    camera->GetPosition(&cameraPosition.x);
                    World *world = g_clientExoApp->world;
                    if (world != 0 && world->IsRayClear(&cameraPosition.x, &pos.x, 0x3024, 0.0f))
                    {
                        unobstructed = true;
                    }
                }
            }
        }
    }
    int gameMode = g_clientExoApp->GetGameMode();
    bool showFloaties = gameMode == ScriptConst::GM_EXPLORE || gameMode == ScriptConst::GM_COMBAT ||
                        gameMode == ScriptConst::GM_PARTYPICKER;
    if (onScreen)
    {
        if (unobstructed)
        {
            if (!showFloaties)
                goto hide;
            if (!visible)
            {
                Show();
                goto visible;
            }
        }
        if (showFloaties && unobstructed)
            goto visible;
    }
hide:
    if (!visible)
        return;
    Hide();
visible:
    if (visible)
    {
        Math::Vector4f cameraPosition;
        cameraPosition.x = 0.0f;
        cameraPosition.y = 0.0f;
        cameraPosition.z = 0.0f;
        camera->GetPosition(&cameraPosition.x);
        stage.z = Math::Vector4f::Distance(pos, cameraPosition);
        if (stage.NotEquals3(&stagePositionAndDistance))
        {
            stagePositionAndDistance = stage;
            stagePositionChanged = true;
        }
    }
}

// From src/GUI/0x00764A40_StatsFloaty_Init.cpp
// FUNCTION: 0x00764A40
void StatsFloaty::Init(bool announce, void *obj, unsigned int id)
{
    Floaty::Init(announce, obj, id);
    memset(&lastStats, 0, sizeof(lastStats));
    if (announce)
    {
        QueueCreate(0);
    }
}

// From src/GUI/0x00764A80_MessageFloaty_Init.cpp
// FUNCTION: 0x00764A80
void MessageFloaty::Init(bool announce, void *obj, unsigned int id)
{
    Floaty::Init(announce, obj, id);
    secondsRemaining = 4.0f;
    if (announce)
    {
        QueueCreate(1);
    }
}

// From src/GUI/0x00764AB0_IconFloaty_Init.cpp
// FUNCTION: 0x00764AB0
void IconFloaty::Init(bool announce, void *obj, unsigned int id)
{
    Floaty::Init(announce, obj, id);
    if (announce)
    {
        Floaty::QueueCreate(2);
    }
}

// From src/GUI/0x00764AE0_ActionBarFloaty_Init.cpp
// FUNCTION: 0x00764AE0
void ActionBarFloaty::Init(bool announce, void *obj, unsigned int id)
{
    Floaty::Init(announce, obj, id);
    lastProgress = -1.0f;
    lastProgressWasInterrupted = false;
    if (announce)
    {
        QueueCreate(3);
    }
}

// From src/GUI/0x00764B20_ActionBarFloaty_Update.cpp
// FUNCTION: 0x00764B20
void ActionBarFloaty::Update(float dt)
{
    Floaty::Update(dt);
    CCCreature *creature = static_cast<CCObject *>(targetObject)->GetCreature();
    if (creature == 0)
        return;
    GuiMovie *movie = g_scaleformManager->FindMovie(g_floatyLayerMovieName);
    if (movie == 0)
        return;
    SubActionProgress *action = creature->GetOrCreateSubActionProgress();
    float progress = action->progress.Get();
    bool interrupted = creature->GetOrCreateSubActionProgress()->interrupted;
    if (progress != lastProgress || interrupted != lastProgressWasInterrupted)
    {
        GFxValue args[3];
        args[0].SetNumber(floatyId);
        args[1].SetNumber(progress);
        args[2].SetBoolean(creature->GetOrCreateSubActionProgress()->interrupted);
        movie->Invoke("FloatyLayer.UpdateActionBarFloatyData", 0, args, 3);
    }
    lastProgressWasInterrupted = interrupted;
    lastProgress = progress;
}

// From src/GUI/0x00764C30_OffscreenIndicatorFloaty_Init.cpp
// FUNCTION: 0x00764C30
void OffscreenIndicatorFloaty::Init(bool announce, void *obj, unsigned int id)
{
    Floaty::Init(announce, obj, id);
    lastScreenX = 0;
    lastScreenY = 0;
    if (announce)
    {
        Floaty::QueueCreate(4);
    }
}

// FUNCTION: 0x00764C60
void DebugWorldSpaceTextFloaty::Init(bool show, void *target, unsigned int extra)
{
    Floaty::Init(show, target, extra);
    if (show)
    {
        Floaty::QueueCreate(5);
    }
}

// FUNCTION: 0x00764C90
void DebugWorldSpaceTextFloaty::Update(float dt)
{
    float x = 0.0f;
    float y = 0.0f;
    bool onScreen = false;
    Graphics::ICamera *camera = g_graphics->GetCurrentScene()->GetCamera();
    if (camera != 0)
    {
        FloatyLayer::Get()->WorldToStage(&worldPosition.x, &x, &y, &onScreen);
        if (onScreen)
            Show();
        else
            Hide();

        if (visible != 0)
        {
            GuiMovie *movie;
            {
                float distance;
                Math::Vector4f position;
                position.x = 0.0f;
                position.y = 0.0f;
                position.z = 0.0f;
                camera->GetPosition(&position.x);
                distance = Math::Vector4f::Distance(worldPosition, position);
                movie = g_scaleformManager->FindMovie(g_floatyLayerMovieName);
                if (movie != 0)
                {
                    {
                        GFxValue result;
                        GFxValue args[4];
                        double id = (double)floatyId;
                        args[0].SetNumber(id);
                        args[1].SetNumber((double)x);
                        args[2].SetNumber((double)y);
                        args[3].SetNumber((double)distance);
                        movie->Invoke("FloatyLayer.SetFloatyPosition", &result, args, 4);
                    }
                }
            }

            if (movie != 0)
            {
                GFxValue args[2];
                double id = (double)floatyId;
                args[0].SetNumber(id);
                args[1].SetStringW(text.c_str());
                movie->Invoke("FloatyLayer.UpdateDebugWorldSpaceTextFloatyData", 0, args, 2);
            }
        }
    }
}

static inline float PropTotal(CCCreatureStats *st, unsigned int id)
{
    CreatureProperties &p = st->properties;
    if (id < 1000 && id < p.InlineSize() && p[id])
        return (*p.GetProperty(id))->GetTotal();
    else if (id >= 1000 && id < 2000 && id - 1000 < p.heroicProperties.InlineSize() &&
             *p.heroicProperties.At(id - 1000))
        return (*p.heroicProperties.At(id - 1000))->GetTotal();
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.InlineSize() &&
             CreatureProperties::s_partyProperties[id - 2000])
        return (*CreatureProperties::s_partyProperties.At(id - 2000))->GetTotal();
    return 0.0f;
}

static inline float PropCurrent(CCCreatureStats *st, unsigned int id)
{
    CreatureProperties &p = st->properties;
    if (id < 1000 && id < p.InlineSize() && p[id])
        return (*p.GetProperty(id))->GetCurrent();
    else if (id >= 1000 && id < 2000 && id - 1000 < p.heroicProperties.InlineSize() &&
             *p.heroicProperties.At(id - 1000))
        return (*p.heroicProperties.At(id - 1000))->GetCurrent();
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.InlineSize() &&
             CreatureProperties::s_partyProperties[id - 2000])
        return (*CreatureProperties::s_partyProperties.At(id - 2000))->GetCurrent();
    return 0.0f;
}

// FUNCTION: 0x00764E40
void StatsFloaty::Update(float dt)
{
    Floaty::Update(dt);
    ECBase::ECString name(*static_cast<CCObject *>(targetObject)->nameAttribute.GetValueAddress()->GetText());
    CCObject *object = static_cast<CCObject *>(targetObject);
    StatsSnapshot s = {1, 0, 0, 0};
    CCCreature *c = object->GetCreature();
    if (c)
    {
        s.currentHealth = (int)PropCurrent(c->stats.Get(), ScriptConst::PROPERTY_DEPLETABLE_HEALTH);
        s.totalHealth = (int)PropTotal(c->stats.Get(), ScriptConst::PROPERTY_DEPLETABLE_HEALTH);

        if (c->isHostile.Get() || c->isInParty.Get() || c->IsInCombat())
            s.flags = 3;
        s.flags += c->stats.Get()->ClassHasMana() ? 8 : 0;
        int partyBits = c->isInParty.Get() ? 0x40 : 0;
        partyBits += c->isDeadAttribute.Get() ? 0x10 : 0;
        int combined = (c->isHostile.Get() ? 0x20 : 0) + s.flags;
        s.flags = combined + partyBits;
        s.rank = c->rank.Get();
    }
    if (name.size() == 0)
        name = *static_cast<CCObject *>(targetObject)->tagAttribute.Get();
    bool changed = !(s == lastStats);
    if (changed)
    {
        lastStats.flags = s.flags;
        lastStats.currentHealth = s.currentHealth;
        lastStats.totalHealth = s.totalHealth;
        lastStats.rank = s.rank;
        g_floatyBatchUpdateStatsIDs.push_back(floatyId);
        g_floatyBatchUpdateStatsFlags.push_back(s.flags);
        g_floatyBatchUpdateStatsNames.push_back(name);
        g_floatyBatchUpdateStatsCurrentHealths.push_back(+s.currentHealth);
        g_floatyBatchUpdateStatsTotalHealths.push_back(+s.totalHealth);
        g_floatyBatchUpdateStatsRanks.push_back(+s.rank);
    }
}

// From src/GUI/0x00765120_MessageFloaty_SetMessage.cpp
// FUNCTION: 0x00765120
void MessageFloaty::SetMessage(ECBase::ECString *text, int style, unsigned int colour, float duration)
{
    messageStyle = style;
    if ((unsigned int)style > ScriptConst::FLOATY_MESSAGE)
    {
        if ((unsigned int)style > ScriptConst::FLOATY_CRITICAL_HIT)
        {
            if (style == 3)
            {
                secondsRemaining = 0.0f;
                duration = 2147483648.0f;
                goto done;
            }
        }
        else
        {
            secondsRemaining = 1.25f;
            if (CCObject *object = static_cast<CCObject *>(targetObject))
            {
                _mm_store_ps(&fixedWorldPosition.x, object->position.v);
                double t = static_cast<CCObject *>(targetObject)->GetHeight(false) + 0.10000000149011612;
                useFixedWorldPosition = true;
                fixedWorldPosition.z = (float)(t + fixedWorldPosition.z);
            }
            goto done;
        }
    }
    secondsRemaining = (float)(duration + 2.0);
done:
    g_floatyBatchUpdateMessageIDs.push_back(floatyId);
    g_floatyBatchUpdateMessageStrings.push_back(*text);
    g_floatyBatchUpdateMessageStyles.push_back(style);
    g_floatyBatchUpdateMessageColours.push_back(colour);
    g_floatyBatchUpdateMessageDurations.push_back(duration);
}

// From src/GUI/0x007651F0_IconFloaty_SetIcon.cpp
// FUNCTION: 0x007651F0
void IconFloaty::SetIcon(const ECBase::ECString *name)
{
    g_floatyBatchUpdateIconIDs.push_back(this->floatyId);
    g_floatyBatchUpdateIconNames.push_back(*name);
}

// From src/GUI/0x00765210_OffscreenIndicatorFloaty_Update.cpp
// FUNCTION: 0x00765210
void OffscreenIndicatorFloaty::Update(float dt)
{
    float zero = 0.0f;
    if (secondsRemaining > zero)
    {
        dt = secondsRemaining - dt;
        secondsRemaining = dt;
        if (dt < 0.0f)
        {
            pendingRemoval = 1;
            return;
        }
    }
    CCCreature *creature = static_cast<CCObject *>(targetObject)->GetCreature();
    if (creature == 0)
    {
        return;
    }
    int x = 0;
    int y = 0;
    creature->GetOffscreenIndicatorPosition(&x, &y);
    int gameMode = g_clientExoApp->GetGameMode();
    bool inParty = creature->isInParty.Get();
    long indicatorType;
    bool show;
    if (inParty != 0)
    {
        indicatorType = 0;
        show = gameMode == ScriptConst::GM_COMBAT && g_clientExoApp->gameModeController->cameraController->vf3C();
    }
    else
    {
        show = gameMode == ScriptConst::GM_COMBAT;
        indicatorType = 1;
    }
    if (show)
        goto showIndicator;
    if (visible == 1)
    {
        Hide();
    }
    return;
showIndicator:
    if (visible == 0)
    {
        Show();
    }
    if (x == lastScreenX && y == lastScreenY)
    {
        return;
    }
    lastScreenY = y;
    lastScreenX = x;
    g_floatyBatchUpdateOffscreenIDs.push_back(floatyId);
    g_floatyBatchUpdateOffscreenTypes.push_back(indicatorType);
    g_floatyBatchUpdateOffscreenXs.push_back(*(long *)&x);
    g_floatyBatchUpdateOffscreenYs.push_back(*(long *)&y);
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Floaty::HasStyle(int)
{
    return false;
}

// the exe folds these trivial bodies with Stub::NoOp_4 (0x00455850)
void Floaty::SetIcon(const ECBase::ECString *)
{
}

void Floaty::OnSignalDamage(void *)
{
}
