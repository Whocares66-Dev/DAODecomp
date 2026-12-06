#include "PCH/GUIPCH.h"
#include "FloatyLayer.h"
#include "CClientExoApp.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ICamera.h"
#include "Graphics/ISceneInstance.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"
#include "Floaty.h"
#include "StatsFloaty.h"
#include "MessageFloaty.h"
#include "IconFloaty.h"
#include "ActionBarFloaty.h"
#include "DebugWorldSpaceTextFloaty.h"
#include "CCObject.h"
#include "CRoom.h"
#include "CameraControllerExplore.h"
#include "GameModeController.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CreatureProperties.h"
#include "CreatureProperty.h"
#include "TlkString.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <string.h>
#include "World.h"

#include <vector>

#include "OffscreenIndicatorFloaty.h"

// The executable calls the VC8 string constructor and destructor out of line.
// Declare specializations only; their implementations belong to the library.
template <> __declspec(noinline) std::basic_string<wchar_t>::basic_string();
template <> __declspec(noinline) std::basic_string<wchar_t>::~basic_string();
template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::Get() const throw()
{
    return this->value;
}

// The exe pushes these IDs through the pointer-element push_back; the objects are the unsigned/int arrays
// FloatyLayer reads (same layout).
template <class P, class T> static __forceinline void PushAsPointer(ECBase::ECDynArray<T> &a, const T &value)
{
    reinterpret_cast<ECBase::ECDynArray<P> &>(a).push_back(reinterpret_cast<P const &>(value));
}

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
DebugWorldSpaceTextFloaty::DebugWorldSpaceTextFloaty()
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
    char cVar1 = static_cast<CCCreature *>(creature)->isHostile.Get();
    if (cVar1 != 0)
    {
        this->secondsRemaining = s_damageHighlightSeconds;
    }
}

// From src/GUI/0x007647B0_Floaty_QueueCreate.cpp
// FUNCTION: 0x007647B0
void Floaty::QueueCreate(int symbolId)
{
    PushAsPointer<void *>(g_floatyBatchCreateIDs, floatyId);
    PushAsPointer<int *>(g_floatyBatchCreateSymbolIDs, symbolId);
}

// From src/GUI/0x007647D0_Floaty_QueueDestroy.cpp
// FUNCTION: 0x007647D0
void Floaty::QueueDestroy()
{
    PushAsPointer<void *>(g_floatyBatchDestroyIDs, floatyId);
}

// From src/GUI/0x007647E0_Floaty_Show.cpp
// FUNCTION: 0x007647E0
void Floaty::Show()
{
    visible = true;
    PushAsPointer<void *>(g_floatyBatchShowIDs, floatyId);
}

// From src/GUI/0x00764800_Floaty_Hide.cpp
// FUNCTION: 0x00764800
void Floaty::Hide()
{
    visible = false;
    PushAsPointer<void *>(g_floatyBatchHideIDs, floatyId);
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
        *(__m128 *)&pos = *(__m128 *)&fixedWorldPosition;
    }
    else
    {
        CCObject *obj = (CCObject *)targetObject;
        *(__m128 *)&pos = *(__m128 *)&obj->position;
        pos.z = (float)(obj->GetHeight(false) + 0.10000000149011612 + pos.z);
    }
    Vector3 local40;
    local40.x = 0.0f;
    local40.y = 0.0f;
    bool onScreen = false;
    bool bVar3 = false;
    Graphics::ISceneInstance *obj2 = g_graphics->GetCurrentScene();
    Graphics::ICamera *piVar4 = static_cast<Graphics::ICamera *>(obj2->GetCamera());
    if (piVar4 != 0)
    {
        FloatyLayer::Get()->WorldToStage((const float *)&pos, &local40.x, &local40.y, &onScreen);
        if (onScreen)
        {
            if (IsKind(1) || IsKind(2))
            {
                bVar3 = true;
            }
            else
            {
                CRoom *room = ((CCObject *)targetObject)->room;
                if (room == 0 || room->seenState == 1)
                {
                    Math::Vector4f tmp;
                    tmp.x = 0.0f;
                    tmp.y = 0.0f;
                    tmp.z = 0.0f;
                    piVar4->GetPosition((float *)(&tmp));
                    World *world = (World *)(g_clientExoApp->world);
                    if (world != 0 && world->IsRayClear(&tmp, &pos, 0x3024, 0.0f))
                    {
                        bVar3 = true;
                    }
                }
            }
        }
    }
    int gm = g_clientExoApp->GetGameMode();
    bool bVar2 = gm == 0 || gm == 1 || gm == 0xc;
    if (onScreen)
    {
        if (bVar3)
        {
            if (!bVar2)
                goto hide;
            if (!visible)
            {
                Show();
                goto visible;
            }
        }
        if (bVar2 && bVar3)
            goto visible;
    }
hide:
    if (!visible)
        return;
    Hide();
visible:
    if (visible)
    {
        Math::Vector4f tmp;
        tmp.x = 0.0f;
        tmp.y = 0.0f;
        tmp.z = 0.0f;
        piVar4->GetPosition((float *)(&tmp));
        local40.z = Math::Vector4f::Distance(pos, tmp);
        if (local40.NotEquals3(&stagePositionAndDistance))
        {
            stagePositionAndDistance = local40;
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
    FloatyTarget *p = static_cast<FloatySource *>(targetObject)->GetTarget();
    if (p == 0)
        return;
    GuiMovie *m = g_scaleformManager->FindMovie(g_floatyLayerMovieName);
    if (m == 0)
        return;
    float f = ((FloatyData *)p->GetFloatyData2())->value.Get();
    bool c = p->GetFloatyData()->flag;
    if (f != lastProgress || c != lastProgressWasInterrupted)
    {
        GFxValue args[3];
        args[0].SetNumber(floatyId);
        args[1].SetNumber(f);
        args[2].SetBoolean(p->GetFloatyData()->flag);
        m->Invoke("FloatyLayer.UpdateActionBarFloatyData", 0, args, 3);
    }
    lastProgressWasInterrupted = c;
    lastProgress = f;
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
    Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(
        static_cast<Graphics::ISceneInstance *>(g_graphics->GetCurrentScene())->GetCamera());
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
                distance =
                    Math::Vector4f::Distance(*reinterpret_cast<const Math::Vector4f *>(&worldPosition), position);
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

static __forceinline float PropTotal(CCCreatureStats *st, unsigned int id)
{
    CreatureProperties &p = st->properties;
    if (id < 1000 && id < p.InlineSize() && p[id])
        return (*p.GetProperty(id))->GetTotal();
    else if (id >= 1000 && id < 2000 && id - 1000 < p.heroicProperties.InlineSize() &&
             *static_cast<CreatureProperties *>(&p.heroicProperties)->GetProperty(id - 1000))
        return (*static_cast<CreatureProperties *>(&p.heroicProperties)->GetProperty(id - 1000))->GetTotal();
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.InlineSize() &&
             CreatureProperties::s_partyProperties[id - 2000])
        return (*static_cast<CreatureProperties *>(&CreatureProperties::s_partyProperties)->GetProperty(id - 2000))
            ->GetTotal();
    return 0.0f;
}

static __forceinline float PropCurrent(CCCreatureStats *st, unsigned int id)
{
    CreatureProperties &p = st->properties;
    if (id < 1000 && id < p.InlineSize() && p[id])
        return (*p.GetProperty(id))->GetCurrent();
    else if (id >= 1000 && id < 2000 && id - 1000 < p.heroicProperties.InlineSize() &&
             *static_cast<CreatureProperties *>(&p.heroicProperties)->GetProperty(id - 1000))
        return (*static_cast<CreatureProperties *>(&p.heroicProperties)->GetProperty(id - 1000))->GetCurrent();
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.InlineSize() &&
             CreatureProperties::s_partyProperties[id - 2000])
        return (*static_cast<CreatureProperties *>(&CreatureProperties::s_partyProperties)->GetProperty(id - 2000))
            ->GetCurrent();
    return 0.0f;
}

extern ECBase::ECDynArray<unsigned int> g_floatyBatchUpdateStatsIDs;
extern ECBase::ECDynArray<int> g_floatyBatchUpdateStatsFlags;
extern ECBase::ECDynArray<ECBase::ECString> g_floatyBatchUpdateStatsNames;
extern ECBase::ECDynArray<int> g_floatyBatchUpdateStatsCurrentHealths;
extern ECBase::ECDynArray<int> g_floatyBatchUpdateStatsTotalHealths;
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
        s.currentHealth = (int)PropCurrent(c->stats.Get(), 7);
        s.totalHealth = (int)PropTotal(c->stats.Get(), 7);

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
    union {
        int whole;
        unsigned char byte;
    } same;
    same.whole = s.flags == lastStats.flags && s.currentHealth == lastStats.currentHealth &&
                 s.totalHealth == lastStats.totalHealth && s.rank == lastStats.rank;
    bool different = !same.byte;
    if (different)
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
    if ((unsigned int)style > 0)
    {
        if ((unsigned int)style > 2)
        {
            if (style == 3)
            {
                this->duration = 0.0f;
                duration = 2147483648.0f;
                goto done;
            }
        }
        else
        {
            this->duration = 1.25f;
            if (this->target != 0)
            {
                CCObject *object = this->target;
                _mm_store_ps(&this->Floaty::fixedWorldPosition.x, object->position.v);
                void *volatile &targetAfterPosition = targetObject;
                double t = static_cast<CCObject *>(targetAfterPosition)->GetHeight(false) + 0.10000000149011612;
                this->useFixedPosition = true;
                this->fixedPositionZ = (float)(t + this->fixedPositionZ);
            }
            goto done;
        }
    }
    this->duration = (float)(duration + 2.0);
done:
    PushAsPointer<void *>(g_floatyBatchUpdateMessageIDs, floatyId);
    g_floatyBatchUpdateMessageStrings.push_back(*text);
    g_floatyBatchUpdateMessageStyles.push_back(style);
    PushAsPointer<void *>(g_floatyBatchUpdateMessageColours, colour);
    g_floatyBatchUpdateMessageDurations.push_back(duration);
}

// From src/GUI/0x007651F0_IconFloaty_SetIcon.cpp
// FUNCTION: 0x007651F0
void IconFloaty::SetIcon(const std::wstring *name)
{
    PushAsPointer<void *>(g_floatyBatchUpdateIconIDs, this->floatyId);
    g_floatyBatchUpdateIconNames.push_back(*reinterpret_cast<const ECBase::ECString *>(name));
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
    CCObject *obj = static_cast<FloatyTarget *>(Floaty::targetObject)->GetCreature();
    if (obj == 0)
    {
        return;
    }
    *(int *)&dt = 0;
    int a0 = 0;
    obj->GetOffscreenIndicatorPosition((int *)&dt, &a0);
    int gameMode = g_clientExoApp->GetGameMode();
    char cVar1 = static_cast<CCCreature *>(obj)->isInParty.Get();
    int a1;
    bool show;
    if (cVar1 != 0)
    {
        a1 = 0;
        show = gameMode == 1 && g_clientExoApp->gameModeController->cameraController->vf3C();
    }
    else
    {
        show = gameMode == 1;
        a1 = 1;
    }
    if (show)
        goto LAB_show;
    if (visible == 1)
    {
        Hide();
    }
    return;
LAB_show:
    if (visible == 0)
    {
        Show();
    }
    if (*(int *)&dt == lastScreenX && a0 == lastScreenY)
    {
        return;
    }
    lastScreenY = a0;
    lastScreenX = *(int *)&dt;
    PushAsPointer<void *>(g_floatyBatchUpdateOffscreenIDs, floatyId);
    g_floatyBatchUpdateOffscreenTypes.push_back(*(long *)&a1);
    g_floatyBatchUpdateOffscreenXs.push_back(*(long *)&dt);
    g_floatyBatchUpdateOffscreenYs.push_back(*(long *)&a0);
}

// the exe folds this trivial body with Stub::ReturnFalse_4 (0x0091FC50)
bool Floaty::HasStyle(int)
{
    return false;
}

// the exe folds these trivial bodies with Stub::NoOp_4 (0x00455850)
void Floaty::SetIcon(const std::wstring *)
{
}

void Floaty::OnSignalDamage(void *)
{
}

// FUNCTION: 0x0053CC40 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::ExternalStorage,SmartData::ObserverNotification>::Get
