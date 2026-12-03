// The original translation unit of the object 0x00709280..0x00713F00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ECBase/ECStringHashParams.h"
#include "GUI/GUIPopupLayer.h"
#include "AIMaster.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "IGUISystem.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PopupData.h"
#include "ScriptDialogResultMessage.h"
#include "SmartData/TokenManager.h"

template <class T, template <class> class Lookup>
static __forceinline void SetPopupAttribute(SmartData::Attribute<T, Lookup> &attribute,
                                            typename SmartData::AttributeArg<T>::Type value)
{
    attribute.Set(value);
}

#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"
#include <new>
#include "ScriptVariableNames.h"
#include "SelectPartyMemberIndexMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"

#include "GraphicsStructures/SelectionBox.h"
#include "Math/Vector3f.h"
#include "NoWinClassMacros.h"
#include "GameModeExplore.h"
#include "GameMode.h"
#include "GameModeController.h"
#include "CameraControllerBase.h"
#include "CameraControllerExplore.h"
#include "CameraRig.h"
#include "CClientOptions.h"
#include "C2DASource.h"
#include "EclipseGame.h"
#include "GdaStore.h"
#include "OnlineFeatures.h"
#include "CCArea.h"
#include "CCCombatData.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCObject.h"
#include "CCParty.h"
#include "CCPlaceable.h"
#include "CDataArrays.h"
#include "CRules.h"
#include "Command.h"
#include "CursorTarget.h"
#include "EffectsHolder.h"
#include "FloatyLayer.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/PrintToConsoleMessage.h"
#include "Input.h"
#include "InputModes.h"
#include "MovementPath.h"
#include "Orders.h"
#include "PlayerSteering.h"
#include "Quaternion.h"
#include "Rect.h"
#include "ScreenFade.h"
#include "Stub.h"
#include "TargetIterator.h"
#include "AreaObjectsIterator.h"
#include "TutorialControl.h"
#include "VfxManager.h"
#include "VisualEffectParams.h"
#include "World/RaycastHit.h"
#include "Angle.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ICamera.h"
#include "Graphics/ISceneInstance.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include "ECStack.h"
#include "SmartData/Attribute.h"
#include "SmartData/IAttribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/GameMessage.h"
#include "Messages/Message.h"
#include "Messages/MessageObserver.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observable.h"
#include "Messages/Observer.h"
#include "FocusCameraOnObject.h"
#include "SelectNextCharacterMessage.h"
#include "SelectPreviousCharacterMessage.h"
#include "PerformUseObjectMessage.h"
#include "ShowAllFloatiesMessage.h"
#include "HideAllFloatiesMessage.h"
#include "CameraZoomInMessage.h"
#include "CameraZoomOutMessage.h"
#include "PreMoveCharacterToLocationMessage.h"
#include "MoveCharacterToLocationMessage.h"
#include "ToggleRunWalkMessage.h"
#include "ToggleTacticalCameraMessage.h"
#include "ToggleFullPartySelectMessage.h"
#include "ToggleHoldPartyMessage.h"
#include "SelectPartyMemberUnderCursorMessage.h"
#include "ShowPartyPickerMessage.h"
#include "CenterOnMainPartyMemberMessage.h"
#include "CenterOnObjectUnderCursorMessage.h"
#include "CenterOnObjectMessage.h"
#include "SetQuickslotMessage.h"
#include "ActivateLinearTargetModeMessage.h"
#include "ActivateAnalogTargetModeMessage.h"
#include "EnableObjectGlowMessage.h"
#include "DisableObjectGlowMessage.h"
#include "SelectNextCreatureTargetMessage.h"
#include "SelectPreviousCreatureTargetMessage.h"
#include "TeleportPlayerMessage.h"
#include "SelectNextHostileTargetMessage.h"
#include "SelectPreviousHostileTargetMessage.h"
#include "SelectNextUsableObjectMessage.h"
#include "SelectPreviousUsableObjectMessage.h"
#include "PerformAbilityMessage.h"
#include "PerformAbilityOnPlayerMessage.h"
#include "PerformAbilityOnTargetUnderCursorMessage.h"
#include "PerformAbilityOnSelectedTargetMessage.h"
#include "CancelAbilityTargetingMessage.h"
#include "SelectHostileUnderCursorMessage.h"
#include "PerformPrimaryActionOnTargetUnderCursorMessage.h"
#include "PerformSecondaryActionOnTargetUnderCursorMessage.h"
#include "PerformDefaultActionOnTargetMessage.h"
#include "PerformSecondaryActionOnTargetMessage.h"
#include <intrin.h>
#include <math.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include "AutoLevelUpMessage.h"

Messages::ClassInfo GameModeExplore::s_classInfo = {-1, 0};

#pragma intrinsic(_ReadWriteBarrier)
#pragma warning(disable : 4716)

// Out of line in the exe (0x0067D390)
template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

template __declspec(noinline) std::pair<std::list<int>::iterator, bool>::pair();

namespace Messages
{
bool Send(void *param_1, void *param_2);

}

extern CClientOptions *g_ClientOptions;

extern CRules *g_rules;

extern Eclipse::IGraphicsInternal *g_graphics;

unsigned char g_objectGlowEnabled;

unsigned int g_selectedTarget = 0xffffffff;

CCCreature *__cdecl GetControlledCreature();

unsigned char __cdecl IsObjectOnScreen(void *object, void *offset, int marginX, int marginY);

unsigned int __cdecl RandomBelow(unsigned int max);

float __fastcall ClampReach60(CCCreature *creature, float range);

// The visible x87 body lets VC8 preserve the original XMM load scheduling in
// CastCursorRay / UpdateAim. Kept out of line, as in the executable.
inline __declspec(noinline) Vector3 *Vector3::Normalized(Vector3 *__restrict out, const Vector3 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq <= 0.000001f)
    {
        Vector3 *u = ((Vector3 *)&Vector3f::UnitX());
        out->x = u->x;
        out->y = u->y;
        out->z = u->z;
        return out;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r;
    out->y = v->y * r;
    out->z = v->z * r;
    return out;
}

static __forceinline bool InputIsDown(Input *input, int key)
{
    return input->IsDown(&key);
}

static __forceinline bool IsCursorOverGUI(IGUISystem *gui)
{
    return ((bool(__thiscall *)(IGUISystem *))(*(void ***)gui)[71])(gui);
}

static __forceinline bool IsCameraAboveRoofCutoffBool(CameraControllerExplore *cam)
{
    return ((bool(__thiscall *)(CameraControllerExplore *))(*(void ***)cam)[14])(cam);
}

static __forceinline bool IsObjectActive(CCObject *obj)
{
    SEffectsHolder *eh = static_cast<SEffectsHolder *>(obj);
    return ((bool(__thiscall *)(SEffectsHolder *))(*(void ***)eh)[27])(eh);
}

static __forceinline bool IsObjectPickable(CCObject *obj)
{
    return ((bool(__thiscall *)(CCObject *))(*(void ***)obj)[0x190 / 4])(obj);
}

template __declspec(noinline) CCCreature *&ECBase::ECDynArray<CCCreature *>::operator[](unsigned int);

template __declspec(noinline) __declspec(nothrow) void std::vector<CCCreature *>::_Tidy();

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
{
    return this->value;
}

template <> __forceinline ECBase::ECDynArray<CCCreature *>::~ECDynArray()
{
}

static __forceinline CCCreature *&SelAt(ECBase::ECDynArray<CCCreature *> &v, unsigned int i)
{
    if (i < v.InlineSize())
        return v.RawFirst()[i];
    return ECBase::ECDynArray<CCCreature *>::s_default;
}

static __forceinline bool IsObjectUsableNow(CCObject *obj)
{
    return ((bool(__thiscall *)(CCObject *))(*(void ***)obj)[0x194 / 4])(obj);
}

static __forceinline void SetGuiCursor(IGUISystem *gui, const ECBase::ECString &name)
{
    gui->SetCursor(const_cast<ECBase::ECString *>(&name));
}

static __forceinline void DisplayGuiStatus(IGUISystem *gui, const ECBase::ECString &msg, unsigned int colour)
{
    gui->DisplayStatusMessage(const_cast<ECBase::ECString *>(&msg), colour);
}

static __forceinline void RemoveNamedMember(SmartData::IAttribute *attr, const ECBase::ECString &name)
{
    attr->RemoveMember(attr->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

static __forceinline void ClearToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(((SmartData::IAttribute *)&tm->tokens)->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

template <class O> static __forceinline void RegisterTokenObject(const ECBase::ECString &name, O *object)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    unsigned int h = Crc32Wide((void *)name.c_str(), (int)name.size());
    tm->SetObject(h, object);
    ((SmartData::IAttribute *)&tm->tokens)->SetMemberName(const_cast<ECBase::ECString *>(&name), h);
}

static __forceinline void RegisterNamedMember(SmartData::IAttribute *attr, const ECBase::ECString &name, void *member)
{
    unsigned int h = Crc32Wide((void *)name.c_str(), (int)name.size());
    attr->AddMember(h, member);
    attr->SetMemberName(const_cast<ECBase::ECString *>(&name), h);
}

template <class T> static __forceinline void RegisterMessageText(const ECBase::ECString &name)
{
    MessageFactoryRegistry::Get()->RegisterText<T>(name);
}

static __forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Activate(&slot, name);
}

// The slot and the name as the caller's temporaries (the name built first).
static __forceinline void ActivateInputModeTemp(const int &slot, const ECBase::ECString &name)
{
    InputModes::Get()->Activate(const_cast<int *>(&slot), name);
}

// The name as the caller's temporary, the slot as this call's.
static __forceinline void ActivateInputModeLocal(const ECBase::ECString &name)
{
    ActivateInputModeTemp(2, name);
}

static __forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Deactivate(&slot, name);
}

static __forceinline void PushInputMode(const ECBase::ECString &name)
{
    InputModes::Get()->Push(&name);
}

static __forceinline void PopInputMode(const ECBase::ECString &name)
{
    InputModes::Get()->Pop(name);
}

static __forceinline bool IsGlowKeyDown()
{
    int key = 0x2c;
    return Input::Get()->IsDown(&key);
}

static __forceinline int MinInt(int a, int b)
{
    return a < b ? a : b;
}

static __forceinline int MaxInt(int a, int b)
{
    return a > b ? a : b;
}

// Concatenation helper for GetObjectCursorName (0x0070CDA0)
void DestroyString(ECBase::PoolString *);

typedef void(__thiscall *DestroyStringProc)(ECBase::PoolString *);

typedef ECBase::ECString &(__thiscall *AssignStringProc)(ECBase::ECString *, const ECBase::PoolString &);

struct ConcatTemporary
{
    char storage[sizeof(ECBase::PoolString)];
    __forceinline ConcatTemporary(const ECBase::PoolString &lhs, const wchar_t *rhs, ECBase::PoolString *&result)
    {
        typedef ECBase::PoolString(__cdecl * StandardConcat)(const ECBase::PoolString &, const wchar_t *);
        typedef ECBase::PoolString *(__thiscall * ConcatProc)(const ECBase::PoolString &, void *, const wchar_t *);
        result = ((ConcatProc)(StandardConcat)&std::operator+)(lhs, storage, rhs);
    }
    __forceinline ~ConcatTemporary()
    {
        ((DestroyStringProc)&DestroyString)((ECBase::PoolString *)storage);
    }
};

static __forceinline const ECBase::PoolString &ConcatValue(const ConcatTemporary &, ECBase::PoolString *const &result)
{
    return *result;
}

// Local parameter wrapper for UpdateAim (0x00710F80)
class ScopedVisualEffectParams : public VisualEffectParams
{
  public:
    ScopedVisualEffectParams()
    {
        f0 = 0;
        owner = -1;
        scale = 1.0f;
        tint = 0;
    }
    ~ScopedVisualEffectParams()
    {
        ReleaseTint();
    }
};

// Local flag wrapper for UpdateInteractionMarkers (0x0070D340)
struct InteractionFlag
{
    bool value;
    char pad[3];
    __forceinline InteractionFlag(bool v) : value(v)
    {
    }
    __forceinline operator bool() const
    {
        return value;
    }
};

struct DragPoint
{
    int x, y;
    DragPoint()
    {
    }
    DragPoint(int a, int b) : x(a), y(b)
    {
    }
};

// Handler_0x0070D9A0 specialization (FocusCameraOnObject)
inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, FocusCameraOnObject,
                                                        &GameModeExplore::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const FocusCameraOnObject &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_FocusCameraOnObject);
}

#include "GameModeData.h"
#include "GameModeFlyCam.h"
#include "NextPageMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "PrevPageMessage.h"
#include "LodManager.h"
#include "GameModeDialog.h"
#include <windows.h>
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SaveLoadProxy.h"
#include "CAmbientDialogManager.h"
#include "Eclipse/IPlatform.h"

#undef GameModeData

extern LodManager g_lodManager;

extern const float g_cameraFarClipDistance;

int Stub_ReturnTrue_4();

class GameModeController;

class CameraRig;

extern CClientExoApp *g_clientExoApp;

static __forceinline void SetCursorText(IGUISystem *gui, const ECBase::ECString &text)
{
    gui->SetCursor(const_cast<ECBase::ECString *>(&text));
}

static __forceinline int GetLastAxisX(const GameMode *mode)
{
    return mode->lastAxis.x;
}

static __forceinline int GetLastAxisY(const GameMode *mode)
{
    return mode->lastAxis.y;
}

// the exe calls the import thunk 0x0041E870 directly (no dllimport)
extern "C" DWORD __stdcall GetTickCount();

static __forceinline Eclipse::IPlatform *GetPlatform(EclipseGame *game)
{
    return game->platform;
}

static __forceinline void SetPlatformCursor(const ECBase::ECString &name)
{
    GetPlatform(EclipseGame::Get())->SetCursorByName(const_cast<ECBase::ECString *>(&name));
}

// The token manager's object is cleared by name: the name is the caller's
// temporary.
static __forceinline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

#include "Geometry.h"
#include "IRoomLayout.h"
#include "Math/Sphere.h"

extern const unsigned char DAT_00B593FC;

namespace Geometry
{
// 0x004EB3B0, also called by the scripting unit.
char InCone2D(const Math::Vector4f *point, float radius, const Math::Vector4f *origin, const Math::Vector4f *direction,
              float angle, float reach);

} // namespace Geometry

static __forceinline unsigned char IsInsideAimedArea(CCObject *object, CursorTarget &target)
{
    switch (target.shape)
    {
    case 1:
        return static_cast<unsigned char>(
            Geometry::WithinRadius2D(&object->position, object->PersonalSpace(), &target.center, target.size));
    case 2: {
        Math::Vector4f direction(-target.direction.x, -target.direction.y, -target.direction.z);
        return Geometry::InCone2D(&object->position, object->PersonalSpace(), &target.center, &direction, target.size,
                                  target.length);
    }
    default:
        return 0;
    }
}

Messages::ClassInfo SetQuickslotMessage::s_classInfo = {-1, 0};

unsigned int SetQuickslotMessage::GetType::s_guard;

class Archive
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void *p);
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8(void *p);
};

#include "World.h"
#include "EC/ModelPlacement.h"
#include "Gff4/StructReader.h"
#include "Math/CollisionOutputParameter.h"
#include "Physics/IPhysicsScene.h"
#include "World/HitResult.h"

// Use the template-view storage for the unaligned orientation between field
// reads.
__forceinline void *operator new(size_t, Gff4::TemplateView *storage)
{
    return storage;
}

inline Math::CollisionOutputParameter::CollisionOutputParameter(void *)
{
    pointX = 0.0f;
    pointY = 0.0f;
    physicsActor = 0;
    pointZ = 0.0f;
    collisionMask = 0;
    normalX = 0.0f;
    ownerSimulatable = 0;
    normalY = 0.0f;
    objectId = -1;
    i2C = 0;
    normalZ = 1.0f;
    const_cast<int &>(volatileWrittenFields) = 0;
    roomId = -1;
    soundMaterial = -1;
    f30 = 0.0f;
}

static __forceinline bool HasBit(unsigned int flags, unsigned int bit)
{
    return ((flags >> bit) & 1) ? true : false;
}

static __forceinline float DistanceSquared(const Math::Vector4f &point, const Math::Vector4f &camera)
{
    Math::Vector4f delta;
    delta.v = _mm_sub_ps(point.v, camera.v);
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
}

static __forceinline float *ProjectablePosition(const Math::Vector4f &position)
{
    return const_cast<float *>(&position.x);
}

template __declspec(noinline) bool std::vector<Math::CollisionOutputParameter>::empty() const;

template <> __forceinline ECBase::ECDynArray<Math::CollisionOutputParameter>::~ECDynArray()
{
}

// FUNCTION: 0x00709280
void GUI::GUIPopupLayer::SetPopupData(void *popupData)
{
    ResetPopup();
    int count = 0;
    PopupData *data = static_cast<PopupData *>(popupData);
    LocString *label = data->locs28;
    do
    {
        const ECBase::ECString *text = label->GetText();
        if (text->size() == 0)
            break;
        ++count;
        ++label;
    } while (count < 4);

    SetPopupAttribute(a0e8, count);
    (&a0c0)->Set(*data->first.GetText());
    (&a210)->Set(*data->locs28[0].GetText());
    (&a260)->Set(*data->locs28[1].GetText());
    (&a2b0)->Set(*data->locs28[2].GetText());
    (&a300)->Set(*data->locs28[3].GetText());
    SetPopupAttribute(a238, data->slots[0]);
    SetPopupAttribute(a288, data->slots[1]);
    SetPopupAttribute(a2d8, data->slots[2]);
    SetPopupAttribute(a328, data->slots[3]);
    SetPopupAttribute(a0f8, static_cast<unsigned char>(data->pad138));
    (&a108)->Set(*data->tail13c.GetText());
}

// FUNCTION: 0x00709400
GUI::GUIPopupLayer::~GUIPopupLayer()
{
}

// FUNCTION: 0x00709610
Messages::ClassInfo *GUI::GUIPopupLayer::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00709670
GUI::GUIPopupLayer::GUIPopupLayer(const GUIPopupLayer &other)
    : GUIScene(other), a0c0(other.a0c0), a0e8(other.a0e8), a0f8(other.a0f8), a108(other.a108), a130(other.a130),
      a140(other.a140), a150(other.a150), a178(other.a178), a1a0(other.a1a0), a1c8(other.a1c8), a1f0(other.a1f0),
      a200(other.a200), a210(other.a210), a238(other.a238), a260(other.a260), a288(other.a288), a2b0(other.a2b0),
      a2d8(other.a2d8), a300(other.a300), a328(other.a328), a350(other.a350), a360(other.a360), a370(other.a370)
{
}

// FUNCTION: 0x007098C0
bool GUI::GUIPopupLayer::HandleMessage_ScriptDialogResultMessage(const ScriptDialogResultMessage &message)
{
    bool result = false;
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        ObjectId moduleId = module->CGameObject_data.Get();
        ObjectId creatureId = g_clientExoApp->GetControlledCreatureId();
        CScriptEvent *event = new CScriptEvent();
        event->creator = creatureId;
        event->SetObject(0, message.ScriptDialogResultMessage_data.field8);
        event->type = 0x4c;
        event->SetInteger(0, message.ScriptDialogResultMessage_data.field0);
        event->SetInteger(1, message.ScriptDialogResultMessage_data.field4);
        event->SetString(0, a108.GetValueAddress());
        g_clientExoApp->aiMaster->DeliverNow(moduleId, moduleId, 10, event);

        IGUISystem *guiSystem = g_clientExoApp->guiSystem;
        if (guiSystem != 0)
        {
            DialogBoxClosedMessage closed;
            Messages::Send(&closed, guiSystem);
        }
        result = true;
    }
    return result;
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPopupLayer, ScriptDialogResultMessage,
                                                        &GUI::GUIPopupLayer::HandleMessage>
    PopupResultHandler;

template <> inline PopupResultHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIPopupLayer::*Callback)(const ScriptDialogResultMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIPopupLayer::HandleMessage_ScriptDialogResultMessage;
}

// FUNCTION: 0x00709A00
void GUI::GUIPopupLayer::RegisterHandler_ScriptDialogResultMessage()
{
    PopupResultHandler *handler = new PopupResultHandler;
    if ((ScriptDialogResultMessage::GetType::s_guard & 1) == 0)
    {
        ScriptDialogResultMessage::GetType::s_guard |= 1;
        ScriptDialogResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    Messages::ClassInfo *info = StaticClassInfo();
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(info),
        reinterpret_cast<unsigned int *>(&ScriptDialogResultMessage::s_classInfo),
        reinterpret_cast<unsigned int>(handler));
}

// FUNCTION: 0x00709A80
SmartData::SmartObject *GUI::GUIPopupLayer::Clone()
{
    return new GUIPopupLayer(*this);
}

// FUNCTION: 0x00709B10
void GUI::GUIPopupLayer::RegisterMessageHandlers()
{
    GUIPopupLayer *self = reinterpret_cast<GUIPopupLayer *>(MessageRegistry::Get());
    self->RegisterHandler_ScriptDialogResultMessage();
}

#pragma warning(push)
#pragma warning(disable : 4716)

// FUNCTION: 0x00709B20
int GUI::GUIPopupLayer::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartObject::RegisterClass();
        }
        GUIPopupLayer::RegisterMessageHandlers();
    }
} // HACK(0x00709B20): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

#pragma warning(pop)

static __forceinline void RegisterPopupToken(const ECBase::ECString &name, GUI::GUIPopupLayer *layer)
{
    SmartData::TokenManager::Get()->RegisterToken(name, layer);
}

static __forceinline void RegisterPopupResultMessage(const ECBase::ECString &name)
{
    MessageFactoryRegistry::Get()->RegisterText<ScriptDialogResultMessage>(name);
}

// The compiler sees the int constructor's body while keeping its call out of
// line.
template <>
inline __declspec(noinline) SmartData::Attribute<int>::Attribute(const int &initialValue) throw()
    : InternalStorage<int>(initialValue)
{
}

// Both scalar constructors let VC8 reuse the argument's temporary stack slot.
template <>
__declspec(noalias) SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::Attribute(
    const unsigned int &initialValue) throw();

// FUNCTION: 0x00709C30
GUI::GUIPopupLayer::GUIPopupLayer()
    : GUIScene(L"PopupLayer", L"PopupLayer", 7, 0, 0x20), a0e8(0), a0f8(0), a130(0), a140(0), a1f0(0), a200(0), a350(0),
      a360(0), a370(static_cast<unsigned int>(-1))
{
    RegisterPopupToken(L"GUIPopupLayer", this);
    AddNamedMember(L"DialogBoxText", &a0c0);
    AddNamedMember(L"NumButtons", &a0e8);
    AddNamedMember(L"InputBox", &a0f8);
    AddNamedMember(L"InputText", &a108);
    AddNamedMember(L"Filter", &a130);
    AddNamedMember(L"Checkbox", &a140);
    AddNamedMember(L"CheckboxText", &a150);
    AddNamedMember(L"CheckboxControlledAttribute", &a178);
    AddNamedMember(L"PickerList", &a1a0);
    AddNamedMember(L"PickerDescriptions", &a1c8);
    AddNamedMember(L"PickerDefault", &a1f0);
    AddNamedMember(L"PickerResult", &a200);
    AddNamedMember(L"Label0", &a210);
    AddNamedMember(L"Callback0", &a238);
    AddNamedMember(L"Label1", &a260);
    AddNamedMember(L"Callback1", &a288);
    AddNamedMember(L"Label2", &a2b0);
    AddNamedMember(L"Callback2", &a2d8);
    AddNamedMember(L"Label3", &a300);
    AddNamedMember(L"Callback3", &a328);
    AddNamedMember(L"ItemSplitAmount", &a350);
    AddNamedMember(L"ItemSplitMax", &a360);
    AddNamedMember(L"ItemStack", &a370);
    RegisterPopupResultMessage(L"ScriptDialogResultMessage");
}

// From src/Core/0x004C0350_WideEqualNoCase.cpp
// Candidate for 0x004C0350 WideEqualNoCase.

// From src/Core/0x004CA9A0_Crc32Wide.cpp
extern const unsigned int g_crc32Table[256];

const unsigned int g_crc32Table[256] = {
    0,          0x77073096, 0xee0e612c, 0x990951ba, 0x76dc419,  0x706af48f, 0xe963a535, 0x9e6495a3, 0xedb8832,
    0x79dcb8a4, 0xe0d5e91e, 0x97d2d988, 0x9b64c2b,  0x7eb17cbd, 0xe7b82d07, 0x90bf1d91, 0x1db71064, 0x6ab020f2,
    0xf3b97148, 0x84be41de, 0x1adad47d, 0x6ddde4eb, 0xf4d4b551, 0x83d385c7, 0x136c9856, 0x646ba8c0, 0xfd62f97a,
    0x8a65c9ec, 0x14015c4f, 0x63066cd9, 0xfa0f3d63, 0x8d080df5, 0x3b6e20c8, 0x4c69105e, 0xd56041e4, 0xa2677172,
    0x3c03e4d1, 0x4b04d447, 0xd20d85fd, 0xa50ab56b, 0x35b5a8fa, 0x42b2986c, 0xdbbbc9d6, 0xacbcf940, 0x32d86ce3,
    0x45df5c75, 0xdcd60dcf, 0xabd13d59, 0x26d930ac, 0x51de003a, 0xc8d75180, 0xbfd06116, 0x21b4f4b5, 0x56b3c423,
    0xcfba9599, 0xb8bda50f, 0x2802b89e, 0x5f058808, 0xc60cd9b2, 0xb10be924, 0x2f6f7c87, 0x58684c11, 0xc1611dab,
    0xb6662d3d, 0x76dc4190, 0x1db7106,  0x98d220bc, 0xefd5102a, 0x71b18589, 0x6b6b51f,  0x9fbfe4a5, 0xe8b8d433,
    0x7807c9a2, 0xf00f934,  0x9609a88e, 0xe10e9818, 0x7f6a0dbb, 0x86d3d2d,  0x91646c97, 0xe6635c01, 0x6b6b51f4,
    0x1c6c6162, 0x856530d8, 0xf262004e, 0x6c0695ed, 0x1b01a57b, 0x8208f4c1, 0xf50fc457, 0x65b0d9c6, 0x12b7e950,
    0x8bbeb8ea, 0xfcb9887c, 0x62dd1ddf, 0x15da2d49, 0x8cd37cf3, 0xfbd44c65, 0x4db26158, 0x3ab551ce, 0xa3bc0074,
    0xd4bb30e2, 0x4adfa541, 0x3dd895d7, 0xa4d1c46d, 0xd3d6f4fb, 0x4369e96a, 0x346ed9fc, 0xad678846, 0xda60b8d0,
    0x44042d73, 0x33031de5, 0xaa0a4c5f, 0xdd0d7cc9, 0x5005713c, 0x270241aa, 0xbe0b1010, 0xc90c2086, 0x5768b525,
    0x206f85b3, 0xb966d409, 0xce61e49f, 0x5edef90e, 0x29d9c998, 0xb0d09822, 0xc7d7a8b4, 0x59b33d17, 0x2eb40d81,
    0xb7bd5c3b, 0xc0ba6cad, 0xedb88320, 0x9abfb3b6, 0x3b6e20c,  0x74b1d29a, 0xead54739, 0x9dd277af, 0x4db2615,
    0x73dc1683, 0xe3630b12, 0x94643b84, 0xd6d6a3e,  0x7a6a5aa8, 0xe40ecf0b, 0x9309ff9d, 0xa00ae27,  0x7d079eb1,
    0xf00f9344, 0x8708a3d2, 0x1e01f268, 0x6906c2fe, 0xf762575d, 0x806567cb, 0x196c3671, 0x6e6b06e7, 0xfed41b76,
    0x89d32be0, 0x10da7a5a, 0x67dd4acc, 0xf9b9df6f, 0x8ebeeff9, 0x17b7be43, 0x60b08ed5, 0xd6d6a3e8, 0xa1d1937e,
    0x38d8c2c4, 0x4fdff252, 0xd1bb67f1, 0xa6bc5767, 0x3fb506dd, 0x48b2364b, 0xd80d2bda, 0xaf0a1b4c, 0x36034af6,
    0x41047a60, 0xdf60efc3, 0xa867df55, 0x316e8eef, 0x4669be79, 0xcb61b38c, 0xbc66831a, 0x256fd2a0, 0x5268e236,
    0xcc0c7795, 0xbb0b4703, 0x220216b9, 0x5505262f, 0xc5ba3bbe, 0xb2bd0b28, 0x2bb45a92, 0x5cb36a04, 0xc2d7ffa7,
    0xb5d0cf31, 0x2cd99e8b, 0x5bdeae1d, 0x9b64c2b0, 0xec63f226, 0x756aa39c, 0x26d930a,  0x9c0906a9, 0xeb0e363f,
    0x72076785, 0x5005713,  0x95bf4a82, 0xe2b87a14, 0x7bb12bae, 0xcb61b38,  0x92d28e9b, 0xe5d5be0d, 0x7cdcefb7,
    0xbdbdf21,  0x86d3d2d4, 0xf1d4e242, 0x68ddb3f8, 0x1fda836e, 0x81be16cd, 0xf6b9265b, 0x6fb077e1, 0x18b74777,
    0x88085ae6, 0xff0f6a70, 0x66063bca, 0x11010b5c, 0x8f659eff, 0xf862ae69, 0x616bffd3, 0x166ccf45, 0xa00ae278,
    0xd70dd2ee, 0x4e048354, 0x3903b3c2, 0xa7672661, 0xd06016f7, 0x4969474d, 0x3e6e77db, 0xaed16a4a, 0xd9d65adc,
    0x40df0b66, 0x37d83bf0, 0xa9bcae53, 0xdebb9ec5, 0x47b2cf7f, 0x30b5ffe9, 0xbdbdf21c, 0xcabac28a, 0x53b39330,
    0x24b4a3a6, 0xbad03605, 0xcdd70693, 0x54de5729, 0x23d967bf, 0xb3667a2e, 0xc4614ab8, 0x5d681b02, 0x2a6f2b94,
    0xb40bbe37, 0xc30c8ea1, 0x5a05df1b, 0x2d02ef8d};

// From src/Core/0x0053DEF0_RandomUnitFloat.cpp
// Candidate for 0x0053DEF0 RandomUnitFloat. Check: python tools/daocheck.py
// <this file>

extern unsigned int g_randomState;

// From src/Core/0x007CD860_GetDoubleAtOffset.cpp
// Candidate for 0x007CD860 GetDoubleAtOffset. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

#include "ClampedUnitFloat.h"

// FUNCTION: 0x0070A9B0
int Rect::ContainsPointWithMargin(int *point, int marginX, int marginY)
{
    if (point[0] >= x + marginX && point[0] < w - marginX + x)
    {
        if (point[1] >= y + marginY && point[1] < h - marginY + y)
        {
            return 1;
        }
    }
    return 0;
}

// From src/Messaging/0x0070AA00_SelectPartyMemberIndexMessage_GetType.cpp
// FUNCTION: 0x0070AA00
void *SelectPartyMemberIndexMessage::GetType()
{
    if ((SelectPartyMemberIndexMessage::GetType::s_guard & 1) == 0)
    {
        SelectPartyMemberIndexMessage::GetType::s_guard = SelectPartyMemberIndexMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0070AA40_SelectPartyMemberIndexMessage_InitType.cpp
// FUNCTION: 0x0070AA40
void SelectPartyMemberIndexMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0070AAA0_SelectPartyMemberIndexMessage_Read.cpp
// FUNCTION: 0x0070AAA0
void SelectPartyMemberIndexMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadUInt16(&partyMemberIndex);
    input->ReadBool(&toggleSelection);
}

// FUNCTION: 0x0070AAD0
bool GameModeExplore::HandleMessage_ShowAllFloatiesMessage(const ::ShowAllFloatiesMessage &messageRef)
{
    void *message = (void *)&messageRef;
    FloatyLayer *layer = FloatyLayer::Get();
    layer->hideAllFloaties = 0;
    return true;
}

// FUNCTION: 0x0070AAE0
bool GameModeExplore::HandleMessage_HideAllFloatiesMessage(const ::HideAllFloatiesMessage &messageRef)
{
    void *message = (void *)&messageRef;
    FloatyLayer *layer = FloatyLayer::Get();
    layer->hideAllFloaties = 1;
    return true;
}

// FUNCTION: 0x0070AAF0
bool GameModeExplore::HandleMessage_PreMoveCharacterToLocationMessage(
    const ::PreMoveCharacterToLocationMessage &messageRef)
{
    void *message = (void *)&messageRef;
    return s_movePressed = true;
}

// FUNCTION: 0x0070AB00
void GameModeExplore::FlagSteeringReset()
{
    s_steeringReset = true;
}

// From src/GameModes/0x0070AB10_GameModeExplore_SetLodBandEdges.cpp
// FUNCTION: 0x0070AB10
void GameModeExplore::SetLodBandEdges()
{
    GameMode::SetLodBandEdges();
    g_lodManager.skipDistanceScale = true;
}

// FUNCTION: 0x0070AB20
int GameModeExplore::AimRingEffect(int param_1, char param_2)
{
    switch (param_1)
    {
    case 1:
        return (param_2 != 0) * 2 + 0x7541;
    case 2:
        return 0x7542;
    default:
        return 0x7541;
    }
} // HACK(0x0070AB20): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

// FUNCTION: 0x0070AB60
void CursorTarget::ResetAbilityTargeting()
{
    attr.Set(0);
    float z = 0.0f;
    size = z;
    length = z;
    ability = 0;
    float t[4];
    t[0] = z;
    abilityType = 0;
    t[1] = z;
    caster = -1;
    t[2] = z;
    targetType = 0;
    areaRow = 0;
    __m128 a = _mm_load_ps(t);
    t[0] = z;
    t[1] = z;
    _ReadWriteBarrier();
    shape = 0;
    center.v = a;
    *(volatile float *)&t[2] = z;
    _mm_store_ps((float *)&direction, _mm_load_ps(t));
    scriptRequest = 0;
    scriptArg3 = 0;
    scriptArg4 = -1;
    scriptArg5 = -1;
    unk68.Assign(L"");
}

// FUNCTION: 0x0070ABE0
int CursorTarget::GetAimTargetType()
{
    if (ability)
        return targetType;
    return scriptRequest;
}

// From src/Messaging/0x0070ABF0_CameraZoomInMessage_GetType.cpp
// FUNCTION: 0x0070ABF0
void *CameraZoomInMessage::GetType()
{
    if ((CameraZoomInMessage::GetType::s_guard & 1) == 0)
    {
        CameraZoomInMessage::GetType::s_guard = CameraZoomInMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0070AC30_CameraZoomOutMessage_GetType.cpp
// FUNCTION: 0x0070AC30
void *CameraZoomOutMessage::GetType()
{
    if ((CameraZoomOutMessage::GetType::s_guard & 1) == 0)
    {
        CameraZoomOutMessage::GetType::s_guard = CameraZoomOutMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x0070AC70_PerformAbilityOnTargetUnderCursorMessage_GetType.cpp
// FUNCTION: 0x0070AC70
void *PerformAbilityOnTargetUnderCursorMessage::GetType()
{
    if ((PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard =
            PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x0070ACB0_PerformPrimaryActionOnTargetUnderCursorMessage_GetType.cpp
// FUNCTION: 0x0070ACB0
void *PerformPrimaryActionOnTargetUnderCursorMessage::GetType()
{
    if ((PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard =
            PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From
// src/Messaging/0x0070ACF0_PerformPrimaryActionOnTargetUnderCursorMessage_InitType.cpp
// FUNCTION: 0x0070ACF0
void PerformPrimaryActionOnTargetUnderCursorMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0070AD50_HideAllFloatiesMessage_GetType.cpp
// FUNCTION: 0x0070AD50
void *HideAllFloatiesMessage::GetType()
{
    if ((HideAllFloatiesMessage::GetType::s_guard & 1) == 0)
    {
        HideAllFloatiesMessage::GetType::s_guard = HideAllFloatiesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0070AD90_SetQuickslotMessage_SetQuickslotMessage.cpp
// FUNCTION: 0x0070AD90
SetQuickslotMessage::SetQuickslotMessage() : creatureId(0), slotIndex(0), abilityId(0)
{
}

// From src/Messaging/0x0070AE00_SetQuickslotMessage_GetType.cpp
// FUNCTION: 0x0070AE00
void *SetQuickslotMessage::GetType()
{
    if ((SetQuickslotMessage::GetType::s_guard & 1) == 0)
    {
        SetQuickslotMessage::GetType::s_guard = SetQuickslotMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0070AE40_SetQuickslotMessage_InitType.cpp
// FUNCTION: 0x0070AE40
void SetQuickslotMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0070AEA0_SetQuickslotMessage_Read.cpp
// FUNCTION: 0x0070AEA0
void SetQuickslotMessage::Read(void *stream)
{
    Archive *s = (Archive *)stream;
    s->Slot8(&this->creatureId);
    s->Slot8(&this->slotIndex);
    s->Slot8(&this->abilityId);
    s->Slot5(&this->itemTag);
    s->Slot5(&this->itemTemplateResRef);
}

// From
// src/Messaging/0x0070AEF0_SetQuickslotMessage_SetQuickslotMessage_constSetQuickslotMessage.cpp
// FUNCTION: 0x0070AEF0
SetQuickslotMessage::SetQuickslotMessage(const SetQuickslotMessage &other)
    : Messages::GameMessage(other), creatureId(other.creatureId), slotIndex(other.slotIndex),
      abilityId(other.abilityId), itemTag(other.itemTag), itemTemplateResRef(other.itemTemplateResRef)
{
}

// Retain constructor vftable initialization, but omit the unused destructor
// store.
class __declspec(novtable) SetQuickslotMessage;

// From src/Messaging/0x0070AF80_SetQuickslotMessage_SetQuickslotMessage.cpp
// FUNCTION: 0x0070AF80
SetQuickslotMessage::~SetQuickslotMessage()
{
}

// From src/Messaging/0x0070AFF0_EnableObjectGlowMessage_GetType.cpp
// FUNCTION: 0x0070AFF0
void *EnableObjectGlowMessage::GetType()
{
    if ((EnableObjectGlowMessage::GetType::s_guard & 1) == 0)
    {
        EnableObjectGlowMessage::GetType::s_guard = EnableObjectGlowMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0070B030_EnableObjectGlowMessage_InitType.cpp
// FUNCTION: 0x0070B030
void EnableObjectGlowMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0070B090_DisableObjectGlowMessage_GetType.cpp
// FUNCTION: 0x0070B090
void *DisableObjectGlowMessage::GetType()
{
    if ((DisableObjectGlowMessage::GetType::s_guard & 1) == 0)
    {
        DisableObjectGlowMessage::GetType::s_guard = DisableObjectGlowMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x0070B0D0_DisableObjectGlowMessage_InitType.cpp
// FUNCTION: 0x0070B0D0
void DisableObjectGlowMessage::InitType()
{
    if ((DisableObjectGlowMessage::GetType::s_guard & 1) == 0)
    {
        DisableObjectGlowMessage::GetType::s_guard = DisableObjectGlowMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x0070B130_SetQuickslotMessage_Create.cpp
// FUNCTION: 0x0070B130
void *SetQuickslotMessage::Create()
{
    return new SetQuickslotMessage();
}

// FUNCTION: 0x0070B1A0
int __cdecl World::CompareHitsByCameraDistance(const void *a, const void *b)
{
    Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
    Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(reinterpret_cast<Stub *>(scene)->GetDword_0xC0());
    if (camera != 0)
    {
        Math::Vector4f position(0.0f, 0.0f, 0.0f);
        camera->GetPosition(&position.x);
        float d1 = DistanceSquared(*static_cast<const Math::Vector4f *>(a), position);
        float d2 = DistanceSquared(*static_cast<const Math::Vector4f *>(b), position);
        if (d1 < d2)
        {
            return -1;
        }
        if (d2 < d1)
        {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x0070B280
GameModeExplore::~GameModeExplore()
{
    SmartData::IAttribute *selfAttr = static_cast<SmartData::IAttribute *>(this);
    RemoveNamedMember(selfAttr, L"GUITargetedPlayer");
    RemoveNamedMember(selfAttr, L"InTargetingMode");
    RemoveNamedMember(selfAttr, L"TargetRadius");
    RemoveNamedMember(selfAttr, L"CrossHairPosX");
    RemoveNamedMember(selfAttr, L"CrossHairPosY");
    RemoveNamedMember(selfAttr, L"PendingTargetID");
    ClearToken(L"GameModeExplore");
}

// FUNCTION: 0x0070B4B0
Messages::ClassInfo *GameModeExplore::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0070B4E0
void *GameModeExplore::IsInTargetingMode()
{
    return (void *)g_abilityTargeting.attr.Get();
}

// The key that shows the selection rings while held (virtual key 0x3a); the key code is passed by address.
static __forceinline bool SelectionRingKeyDown()
{
    int key = 0x3a;
    return Input::Get()->IsDown(&key);
}

// From src/GameModes/0x0070B4F0_World_RaycastHit_operator.cpp
// FUNCTION: 0x0070B4F0
World::RaycastHit &World::RaycastHit::operator=(const RaycastHit &src)
{
    position.x = src.position.x;
    position.y = src.position.y;
    position.z = src.position.z;
    type = src.type;
    objectId = src.objectId;
    isWalkable = src.isWalkable;
    unk1C = src.unk1C;
    ownerSimulatable = src.ownerSimulatable;
    collisionFlags = src.collisionFlags;
    soundMaterial = src.soundMaterial;
    return *this;
}

// FUNCTION: 0x0070B540
bool GameModeExplore::ShouldShowSelectionRings()
{
    return modeNumber == 1 || g_clientExoApp->gameModeController->cameraController->vf3C() || SelectionRingKeyDown();
}

// FUNCTION: 0x0070B590
void GameModeExplore::CastCursorRay()
{
    hitCount = 0;
    World *world = g_clientExoApp->world;
    DragPoint pos;
    Input::Get()->AxisPair(&pos.x, 0x2b);
    if (pos.x <= -1 || pos.y <= -1)
    {
        hitCount = 0;
        return;
    }
    Graphics::ISceneInstance *s = g_graphics->GetCurrentScene();
    Graphics::ICamera *p = static_cast<Graphics::ICamera *>(s->GetCamera());
    if (p != 0)
    {
        __declspec(align(16)) Vector3 dir;
        Math::Vector4f from;
        from.x = 0;
        from.y = 0;
        from.z = 0;
        Math::Vector4f to;
        to.x = 0;
        to.y = 0;
        to.z = 0;
        p->UnprojectScreenPoint(pos.x, pos.y, &from, &to);
        *(__m128 *)&dir = _mm_sub_ps(to.v, from.v);
        __declspec(align(16)) Vector3 norm;
        *(__m128 *)&dir = *(__m128 *)Vector3::Normalized(&norm, &dir);
        int n = world->Raycast(hits, 0x20, &from, (Math::Vector4f *)&dir, 0x2607, true, 0);
        hitCount = n;
        qsort(hits, n, 0x30, World::CompareHitsByCameraDistance);
    }
}

// FUNCTION: 0x0070B6C0
void GameModeExplore::UpdateCamera(float dt)
{
    CameraControllerExplore *cam = g_clientExoApp->gameModeController->cameraController;
    cam->Update(dt);
    if (cameraRig != 0)
    {
        cameraRig->Update(dt);
        UpdateLookAtOffset();
        SmartData::Attribute<float> *p;
        p = &s_cameraPositionX;
        p->Set(cameraRig->finalPosition.x);
        p = &s_cameraPositionY;
        p->Set(cameraRig->finalPosition.y);
        CameraRig *rig = cameraRig;
        p = &s_cameraOrientationY;
        p->Set(Quaternion::Yaw(&rig->orientation));
        Math::Vector4f focus;
        cam = g_clientExoApp->gameModeController->cameraController;
        typedef Math::Vector4f *(__thiscall * GetFocusFn)(CameraControllerExplore *, Math::Vector4f *);
        Math::Vector4f *f1 = ((GetFocusFn)(*(void ***)cam)[12])(cam, &focus);
        p = &s_cameraPivotPositionX;
        p->Set(f1->x);
        cam = g_clientExoApp->gameModeController->cameraController;
        Math::Vector4f *f2 = ((GetFocusFn)(*(void ***)cam)[12])(cam, &focus);
        p = &s_cameraPivotPositionY;
        p->Set(f2->y);
    }
}

// FUNCTION: 0x0070B7D0
void GameModeExplore::UpdateLookAtOffset()
{
    CCCreature *creature = GetControlledCreature();
    if (creature != 0)
    {
        float a, b;
        a = 0.0f;
        b = 0.0f;
        Input *input = Input::Get();
        if (!InputIsDown(input, 0x19) && this->cameraRig != 0)
        {
            __declspec(align(16)) Vector3 v;
            v.x = creature->orientation.x;
            v.y = creature->orientation.y;
            v.z = creature->orientation.z;
            float pitch = Quaternion::Pitch(&this->cameraRig->orientation);
            a = Angle::Wrap(pitch - Vector3::Elevation(&v), -180.0f, 180.0f);
            CameraRig *rig = this->cameraRig;
            float yaw = Quaternion::Yaw(&rig->orientation);
            b = Angle::Wrap(yaw - Vector3::ToAngle(v), -180.0f, 180.0f);
            float absB = fabsf(b);
            if (120.0 < absB)
            {
                a = 0.0f;
                b = 0.0f;
            }
        }
        CameraControllerExplore *cc = g_clientExoApp->gameModeController->cameraController;
        if (IsCameraAboveRoofCutoffBool(cc))
        {
            a = 0.0f;
        }
        creature->SetLookAtOffset(b, a);
    }
}

// From src/GameModes/0x0070B950_GameModeExplore_OnPausedChanged.cpp
// FUNCTION: 0x0070B950
void GameModeExplore::OnPausedChanged(bool paused)
{
    GameMode::OnPausedChanged(paused);
    if ((unsigned char)paused == 0)
    {
        CCCreature *creature = static_cast<CCCreature *>(GetControlledCreature());
        if (creature != 0)
        {
            PlayerSteering *steering = creature->playerSteering;
            steering->StopIfNoInput();
        }
    }
}

// FUNCTION: 0x0070B980
int GameModeExplore::AttackTarget(CCCreature *creature)
{
    if (creature->IsDead() != 0)
    {
        return -1;
    }
    return creature->combatData->attackTargetId;
}

// FUNCTION: 0x0070B9B0
bool GameModeExplore::HandleMessage_FocusCameraOnObject(const ::FocusCameraOnObject &messageRef)
{
    GameModeController *gmc = g_clientExoApp->gameModeController;
    if (gmc != 0 && gmc->cameraController != 0)
    {
        gmc->cameraController->SetTarget(messageRef.targetObjectId);
    }
    return true;
}

// FUNCTION: 0x0070B9E0
bool GameModeExplore::ForwardMessageToParty(void *message)
{
    if (g_clientExoApp->GetParty())
    {
        CCParty *p = g_clientExoApp->GetParty();
        Messages::Send(message, p ? (void *)((char *)p + 0x18) : (void *)0);
    }
    return true;
}

// FUNCTION: 0x0070BA30
void GameModeExplore::BeginTargeting(int ability, int caster, int item)
{
    if (g_ClientOptions->debugOptions.enableController.Get())
    {
        DisplayGuiStatus(g_clientExoApp->guiSystem, L"Target Required", 0xff1493);
        return;
    }
    g_abilityTargeting.ResetAbilityTargeting();
    g_abilityTargeting.ability = ability;
    g_rules->GetInt(1, ability, 0xe1a8f4ea, &g_abilityTargeting.abilityType);
    g_rules->GetInt(1, g_abilityTargeting.ability, 0xf642429, &g_abilityTargeting.targetType);
    CursorTarget *t = &g_abilityTargeting;
    t->caster = caster;
    t->item = item;
    t->attr.Set(1);
    int mode = g_clientExoApp->gameModeController->GetGameMode();
    if (mode == 1 || mode == 0)
    {
        UpdateCursorShape(0.0f);
    }
}

// FUNCTION: 0x0070BB70
void GameModeExplore::BeginScriptTargeting(int a0, float a1, float a2, int a3, int a4, int a5, ECBase::ECString a6)
{
    g_abilityTargeting.ResetAbilityTargeting();
    CursorTarget *t = &g_abilityTargeting;
    t->attr.Set(1);
    g_abilityTargeting.scriptRequest = a0;
    g_abilityTargeting.scriptArg3 = a3;
    g_abilityTargeting.scriptArg4 = a4;
    g_abilityTargeting.scriptArg5 = a5;
    g_abilityTargeting.unk68 = a6;
    g_abilityTargeting.size = a1;
    g_abilityTargeting.length = 0.0f;
    if (a1 != 0.0f)
    {
        g_abilityTargeting.shape = 1;
    }
    int mode = g_clientExoApp->gameModeController->GetGameMode();
    if (mode == 1 || mode == 0)
    {
        this->UpdateCursorShape(0.0f);
    }
}

// FUNCTION: 0x0070BC60
bool GameModeExplore::HandleMessage_PerformUseObjectMessage(const ::PerformUseObjectMessage &messageRef)
{
    typedef void(__thiscall * UseObjectFn)(void *, int, int, unsigned short);
    ((UseObjectFn)&Orders::UseObject)((void *)g_clientExoApp->gameModeController->field_0xAC, messageRef.field4,
                                      messageRef.field8, (unsigned short)messageRef.fieldC);
    return true;
}

// From src/Messaging/0x0070BC90_SelectPartyMemberIndexMessage_Clone.cpp
// FUNCTION: 0x0070BC90
void *SelectPartyMemberIndexMessage::Clone()
{
    return new SelectPartyMemberIndexMessage(*this);
}

// From src/Messaging/0x0070BD00_SelectPartyMemberIndexMessage_GetName.cpp
// FUNCTION: 0x0070BD00
void *SelectPartyMemberIndexMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectPartyMemberIndexMessage");
    return &s_name;
}

// FUNCTION: 0x0070BD70
bool GameModeExplore::HandleMessage_CameraZoomInMessage(const ::CameraZoomInMessage &messageRef)
{
    void *message = (void *)&messageRef;
    g_clientExoApp->gameModeController->cameraController->AddWheelZoomIn();
    return true;
}

// FUNCTION: 0x0070BD90
bool GameModeExplore::HandleMessage_CameraZoomOutMessage(const ::CameraZoomOutMessage &messageRef)
{
    void *message = (void *)&messageRef;
    g_clientExoApp->gameModeController->cameraController->AddWheelZoomOut();
    return true;
}

// FUNCTION: 0x0070BDB0
void GameModeExplore::BeginDragSelect()
{
    s_dragSelecting = true;
    s_dragBoxMoved = false;
    GraphicsStructures::SelectionBox *box =
        (GraphicsStructures::SelectionBox *)g_clientExoApp->guiSystem->GetSelectionBox();
    if (box != 0)
    {
        box->SetCorners(s_dragSelectStart, s_dragSelectStart);
    }
}

// FUNCTION: 0x0070BDF0
void GameModeExplore::RetargetCamera()
{
    CameraControllerBase *cam = g_clientExoApp->gameModeController->cameraController;
    int id = g_clientExoApp->GetControlledCreatureId();
    cam->SetTarget(id);
    g_clientExoApp->gameModeController->cameraController->SyncZoomToScene();
    FlagSteeringReset();
}

// FUNCTION: 0x0070BE30
bool GameModeExplore::HandleMessage_SetQuickslotMessage(const ::SetQuickslotMessage &messageRef)
{
    SetQuickslotMessage *msg = const_cast<SetQuickslotMessage *>(&messageRef);
    CCCreature *creature = g_clientExoApp->GetCreatureById(msg->creatureId);
    if (creature != 0)
    {
        creature->HandleMessage_SetQuickslotMessage(msg);
    }
    return true;
}

// FUNCTION: 0x0070BE60
void GameModeExplore::UpdatePlayerSteering(float dt)
{
    CCCreature *creature = GetControlledCreature();
    if (creature)
    {
        creature->playerSteering->Update(dt);
    }
}

// FUNCTION: 0x0070BE80
int GameModeExplore::MoveTo(int id, const Math::Vector4f *dest, int mode)
{
    *(__m128 *)&lastMoveDestination = *(const __m128 *)dest;
    int result = 0;
    CCCreature *c = g_clientExoApp->GetCreatureById(id);
    if (c != 0 && c->IsDead() == 0 && c->playerSteering != 0)
    {
        result = c->playerSteering->MoveToPoint(const_cast<Math::Vector4f *>(dest), mode);
        Orders::OrderReceived(c, mode);
    }
    return result;
}

// FUNCTION: 0x0070BF00
void GameModeExplore::ClearCursorLookTarget()
{
    if (cursorLookTarget != -1)
    {
        cursorLookTarget = -1;
        {
            SetGuiCursor(g_clientExoApp->guiSystem, L"standard");
        }
        CCCreature *c = GetControlledCreature();
        if (c != 0)
        {
            c->SetLookAtTarget(-1, 2);
        }
    }
}

// FUNCTION: 0x0070BFA0
int __cdecl GameModeExplore::IsCreatureTargetCandidate(void *creature)
{
    CCObject *c = (CCObject *)creature;
    float dist = World::DistanceToCamera(c);
    if (c->objectType == 6 && c->shownInRoom != 0)
    {
        if (IsObjectActive(c))
        {
            Stub *s = (Stub *)&s_targetRadius;
            if ((double)dist <= (double)s->GetFloat_0xC())
            {
                if (IsObjectOnScreen(creature, 0, 0, 0) != 0)
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x0070C020
void GameModeExplore::UpdatePartyFollowers()
{
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        party->RefreshMembers();
    }
}

// FUNCTION: 0x0070C040
void GameModeExplore::SetHoverObject(int param_1)
{
    int cur = s_pendingTargetId.Get();
    if (param_1 != cur)
    {
        CCObject *a = g_clientExoApp->GetObjectById(cur);
        CCObject *b = g_clientExoApp->GetObjectById(param_1);
        if (a != 0)
        {
            a->SetMouseOver(0);
        }
        if (b != 0)
        {
            b->SetMouseOver(1);
        }
        SmartData::Attribute<int> *p = &s_pendingTargetId;
        p->Set(param_1);
    }
}

// FUNCTION: 0x0070C0B0
bool GameModeExplore::HandleMessage_SelectPartyMemberUnderCursorMessage(
    const ::SelectPartyMemberUnderCursorMessage &messageRef)
{
    unsigned int id = cursorObject;
    g_clientExoApp->GetParty()->Select(id, *(const bool *)&messageRef.flag4);
    return true;
}

// FUNCTION: 0x0070C0E0
bool GameModeExplore::HandleMessage_CenterOnMainPartyMemberMessage(const ::CenterOnMainPartyMemberMessage &messageRef)
{
    void *message = (void *)&messageRef;
    CameraControllerExplore *cam = g_clientExoApp->gameModeController->cameraController;
    cam->SnapToTarget();
    return true;
}

// FUNCTION: 0x0070C100
bool GameModeExplore::HandleMessage_CenterOnObjectUnderCursorMessage(
    const ::CenterOnObjectUnderCursorMessage &messageRef)
{
    void *message = (void *)&messageRef;
    unsigned int id = cursorObject;
    g_clientExoApp->GetParty()->Select(id, false);
    CameraControllerExplore *cam = g_clientExoApp->gameModeController->cameraController;
    cam->SnapToTarget();
    return true;
}

// FUNCTION: 0x0070C140
bool GameModeExplore::HandleMessage_CenterOnObjectMessage(const ::CenterOnObjectMessage &messageRef)
{
    g_clientExoApp->GetParty()->Select(messageRef.objectId, false);
    g_clientExoApp->gameModeController->cameraController->SnapToTarget();
    return true;
}

// From
// src/Messaging/0x0070C180_PerformPrimaryActionOnTargetUnderCursorMessage_Clone.cpp
// FUNCTION: 0x0070C180
void *PerformPrimaryActionOnTargetUnderCursorMessage::Clone()
{
    return new PerformPrimaryActionOnTargetUnderCursorMessage(*this);
}

// From
// src/Messaging/0x0070C1F0_PerformPrimaryActionOnTargetUnderCursorMessage_GetName.cpp
// FUNCTION: 0x0070C1F0
void *PerformPrimaryActionOnTargetUnderCursorMessage::GetName()
{
    static ECBase::ECString s_name(L"PerformPrimaryActionOnTargetUnderCursorMessage");
    return &s_name;
}

// From src/Messaging/0x0070C260_SetQuickslotMessage_Clone.cpp
// FUNCTION: 0x0070C260
void *SetQuickslotMessage::Clone()
{
    return new SetQuickslotMessage(*this);
}

// From src/Messaging/0x0070C2D0_SetQuickslotMessage_GetName.cpp
// FUNCTION: 0x0070C2D0
void *SetQuickslotMessage::GetName()
{
    static ECBase::ECString s_name(L"SetQuickslotMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetQuickslotMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SetQuickslotMessage::vf0C()
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetQuickslotMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetQuickslotMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetQuickslotMessage::vf20(int,int,int,int)
{}

// From src/Messaging/0x0070C360_EnableObjectGlowMessage_Clone.cpp
// FUNCTION: 0x0070C360
void *EnableObjectGlowMessage::Clone()
{
    return new EnableObjectGlowMessage(*this);
}

// From src/Messaging/0x0070C3D0_EnableObjectGlowMessage_GetName.cpp
// FUNCTION: 0x0070C3D0
void *EnableObjectGlowMessage::GetName()
{
    static ECBase::ECString s_name(L"EnableObjectGlowMessage");
    return &s_name;
}

// From src/Messaging/0x0070C440_DisableObjectGlowMessage_Clone.cpp
// FUNCTION: 0x0070C440
void *DisableObjectGlowMessage::Clone()
{
    return new DisableObjectGlowMessage(*this);
}

// From src/Messaging/0x0070C4B0_DisableObjectGlowMessage_GetName.cpp
// FUNCTION: 0x0070C4B0
void *DisableObjectGlowMessage::GetName()
{
    static ECBase::ECString s_name(L"DisableObjectGlowMessage");
    return &s_name;
}

// From src/GameModes/0x0070C520_CursorTarget_CursorTarget.cpp
// FUNCTION: 0x0070C520
CursorTarget::CursorTarget() : attr(0), center(0, 0, 0), direction(0, 0, 0)
{
    ResetAbilityTargeting();
}

// FUNCTION: 0x0070C5A0 GameModeExplore::GameModeExplore
GameModeExplore *EmitCopy(const GameModeExplore &other)
{
    return new GameModeExplore(other);
}

// From src/GameModes/0x0070C770_CursorTarget_CursorTarget.cpp
// FUNCTION: 0x0070C770
CursorTarget::~CursorTarget()
{
}

// FUNCTION: 0x0070C7D0
int GameModeExplore::GetTargetingStartObjectId()
{
    CCObject *obj = g_clientExoApp->GetObjectById(controlledAttackTarget);
    if (obj != 0)
    {
        if (obj->CanGlow())
        {
            if (obj->ForScript_IsDead() == 0)
            {
                return obj->CGameObject_data.Get();
            }
        }
    }
    if (g_selectedTarget == 0xffffffff)
    {
        CCCreature *c = GetControlledCreature();
        if (c != 0)
        {
            c = GetControlledCreature();
            return c->CGameObject_data.Get();
        }
        return -1;
    }
    return g_selectedTarget;
}

// FUNCTION: 0x0070C840
bool GameModeExplore::CanMoveTo(void *param)
{
    World::RaycastHit *req = (World::RaycastHit *)param;
    CCArea *area;
    if (req != 0 && req->type == 1 && req->isWalkable != 0)
    {
        if (g_clientExoApp->GetParty() != 0)
        {
            unsigned int id;
            if (g_clientExoApp == 0)
                id = 0xffffffff;
            else
                id = g_clientExoApp->GetControlledCreatureId();
            CCCreature *creature = g_clientExoApp->GetCreatureById(id);
            area = g_clientExoApp->GetControlledCreatureArea();
            if (creature != 0 && area != 0)
            {
                MovementPath *path = creature->Movement();
                if (path != 0)
                {
                    MovementParameters *p = path->parameters;
                    int saved = p->moverId;
                    p->moverId = creature->CGameObject_data.Get();
                    int safe = area->IsLocationSafe((Math::Vector4f *)param, path, false);
                    path->parameters->moverId = saved;
                    if (safe)
                        return true;
                }
            }
        }
    }
    return false;
}

// FUNCTION: 0x0070C900
void GameModeExplore::SetDragSelectHighlight(ECBase::ECDynArray<unsigned int> *param_1, unsigned char param_2)
{
    unsigned int i = 0;
    if (param_1->size() > 0)
    {
        do
        {
            CCCreature *obj = g_clientExoApp->GetCreatureById((*param_1)[i]);
            if (obj != 0)
            {
                obj->dragSelectHighlight = param_2;
                obj->UpdateGlow();
            }
            ++i;
        } while (i < param_1->size());
    }
}

// FUNCTION: 0x0070C970
int GameModeExplore::AttackTargetById(int id)
{
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0)
    {
        return AttackTarget(creature);
    }
    return -1;
}

// FUNCTION: 0x0070C9A0
bool GameModeExplore::HandleMessage_MoveCharacterToLocationMessage(void *message)
{
    if (!s_movePressed)
    {
        g_clientExoApp->guiSystem->PlayGUISound(3, L"Click");
        return true;
    }
    s_movePressed = false;
    CCCreature *creature = GetControlledCreature();
    if (creature == 0)
        return false;
    int r = creature->IsDead();
    if (r == 0 && groundWalkable)
    {
        if (cursorHit != 0)
        {
            MoveTo(creature->CGameObject_data.Get(), (const Math::Vector4f *)cursorHit, -1);
            if (g_clientExoApp->GetModule() != 0)
            {
                if (g_clientExoApp->GetModule()->field_0x498 != 0)
                {
                    CCModule *m = g_clientExoApp->GetModule();
                    m->field_0x498->SendEvent(0x431, 0);
                }
            }
        }
    }
    return true;
}

// FUNCTION: 0x0070CAD0
int GameModeExplore::GetPrimaryActionKind(void *param_1)
{
    CCCreature *a;
    CClientExoApp *app;
    int gm;
    if (param_1 == 0)
        goto zero;
    CCObject *obj = (CCObject *)param_1;
    switch (obj->objectType)
    {
    case 6: {
        app = g_clientExoApp;
        a = obj->GetCreature();
        if (app->GetControlledCreature() == a)
        {
            goto zero;
        }
        CCCreature *creature = GetControlledCreature();
        CCParty *party = g_clientExoApp->GetParty();
        if (party != 0)
        {
            unsigned int id = obj->CGameObject_data.Get();
            if (party->IsInParty(id) == 1)
            {
                if (creature != 0 && creature->combatData->combatState == 0)
                {
                    goto three;
                }
                return -1;
            }
        }
        CCCreature *piVar8 = obj->GetCreature();
        if (piVar8 == 0)
        {
            goto seven;
        }
        gm = g_clientExoApp->gameModeController->GetGameMode();
        if (piVar8->stealthMode == 0)
        {
            if (piVar8->IsDead() == 1)
            {
                unsigned char l = piVar8->HasLootableBodyBag();
                return (l != 0 ? -1 : 0) & 8;
            }
            if (piVar8->isHostile.Get() != 0)
            {
                return 4;
            }
            if (piVar8->dialogNotEmpty != 0 && gm != 1)
            {
            three:
                return 3;
            }
        }
        goto zero;
    }
    case 7:
    seven:
        return 7;
    case 8:
    case 9:
        goto zero;
    case 10: {
        CCPlaceable *p = obj->AsPlaceable();
        if (p != 0 && p->interactive != 0)
        {
            short s0 = p->GetAction(0);
            short s1 = p->GetAction(1);
            if (s0 != 0 || s1 != 0)
            {
                return 8;
            }
        }
        break;
    }
    }
zero:
    return 0;
} // HACK(0x0070CAD0): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

// FUNCTION: 0x0070CC50
int GameModeExplore::GetSecondaryActionKind(void *object)
{
    if (object != 0)
    {
        CCObject *src = (CCObject *)object;
        switch (src->objectType)
        {
        case 6: {
            CClientExoApp *app = g_clientExoApp;
            CCCreature *a = src->GetCreature();
            if (app->GetControlledCreature() != a)
            {
                CCParty *party = g_clientExoApp->GetParty();
                if (party != 0)
                {
                    unsigned int id = src->CGameObject_data.Get();
                    if (party->IsInParty(id) == 1)
                    {
                        return -1;
                    }
                }
                CCCreature *c = src->GetCreature();
                if (c != 0)
                {
                    int mode = g_clientExoApp->gameModeController->GetGameMode();
                    int r = c->IsDead();
                    if (r == 1)
                    {
                        return (c->bodyBagId != 0xffffffff) ? 8 : 0;
                    }
                    if (c->isHostile.Get() != 0)
                    {
                        return 4;
                    }
                    if (c->dialogNotEmpty != 0 && mode != 1)
                    {
                        return 3;
                    }
                }
                else
                {
                    return 7;
                }
            }
            break;
        }
        case 7:
            return 7;
        case 8:
            return 0;
        case 9:
            return 0;
        case 10: {
            CCPlaceable *p = src->AsPlaceable();
            if (p != 0 && p->interactive != 0)
            {
                int s = (unsigned short)p->GetAction(1);
                if (s != 0)
                {
                    bool ne = (s != 4);
                    int r = ne ? 8 : 4;
                    return r;
                }
            }
            break;
        }
        }
    }
    return 0;
}

// FUNCTION: 0x0070CDA0
void GameModeExplore::GetObjectCursorName(CCObject *volatile obj, ECBase::ECString *out)
{
    ECBase::ECString *str = out;
    str->Assign(L"standard");
    CCObject *self = obj;
    unsigned char t = self->objectType;
    if (t == 6)
    {
        CCObject *object = self;
        CCCreature *creature = object->GetCreature();
        obj = (CCObject *)0x32;
        bool down = Input::Get()->IsDown((int *)&obj);
        int action;
        if (!down)
        {
            action = GetPrimaryActionKind(object);
        }
        else
        {
            action = GetSecondaryActionKind(object);
        }
        if (action == 4)
        {
            unsigned flags = 0;
            if (g_clientExoApp->GetParty() != 0)
            {
                flags = g_clientExoApp->GetParty()->GetCommonEffectFlags();
            }
            if (flags & 4)
            {
                out->Assign(L"standard");
            }
            else
            {
                out->Assign(L"attack");
            }
        }
        else if (action == 3)
        {
            if (!creature->isStatue)
            {
                out->Assign(L"converse");
            }
            else
            {
                out->Assign(L"examine");
            }
        }
        else if (action == 8)
        {
            out->Assign(L"chest");
        }
        else
        {
            if (creature->isInParty.Get())
            {
                out->Assign(L"standard");
                _ReadWriteBarrier();
            }
            else if (action == -1)
            {
                _ReadWriteBarrier();
                out->Assign(L"invalid");
            }
            else
            {
                out->Assign(L"standard");
                _ReadWriteBarrier();
            }
        }
    }
    else if (t == 0xa)
    {
        CCPlaceable *p = self->AsPlaceable();
        if (p->interactive != 0)
        {
            unsigned short a = (unsigned short)p->GetAction(0);
            obj = (CCObject *)0x32;
            bool down = Input::Get()->IsDown((int *)&obj);
            C2DASource *table;
            unsigned columnHash;
            unsigned short act;
            if (!down)
            {
                table = g_rules->gdaStore->FindTable(100);
                CCCreature *cr = g_clientExoApp->GetControlledCreature();
                bool ok = cr->CanPerformPlaceableAction(p);
                if (ok)
                {
                    table->GetStringByRowId(a, 0x4f6f860f, out);
                }
                else
                {
                    table->GetStringByRowId(a, 0xd930276d, out);
                }
                columnHash = 0;
                act = a;
                table = 0;
            }
            else
            {
                act = (unsigned short)p->GetAction(1);
                table = g_rules->gdaStore->FindTable(100);
                columnHash = 0x4f6f860f;
            }
            if (down)
                table->GetStringByRowId(act, columnHash, out);
        }
    }
    if (*str != L"standard")
    {
        obj = (CCObject *)0x49;
        if (Input::Get()->IsDown((int *)&obj))
        {
            ECBase::PoolString *result;
            union {
                ECBase::ECString &(ECBase::ECString::*member)(const ECBase::ECString &);
                AssignStringProc proc;
            } assignment;
            assignment.member = &ECBase::ECString::operator=;
            assignment.proc(str, ConcatValue(ConcatTemporary(*str, L"_pressed", result), result));
        }
    }
}

// FUNCTION: 0x0070D030
void GameModeExplore::SelectTarget(int param_1)
{
    if (Input::Get()->IsDown(0x46) || Input::Get()->IsDown(0x3d))
    {
        unk6EC = param_1;
    }
    if (param_1 != (int)g_selectedTarget)
    {
        CCObject *obj = (param_1 != -1) ? g_clientExoApp->GetObjectById(param_1) : 0;
        g_selectedTarget = param_1;
        if (obj != 0)
        {
            Messages::Send(&GUI::PrintToConsoleMessage(obj->tagText + L" targeted", 9, 5.0f),
                           g_clientExoApp->GetGUISystem());
        }
        CCCreature *creature = GetControlledCreature();
        if (creature != 0)
        {
            creature->SetLookAtTarget(g_selectedTarget, 2);
        }
        SetHoverObject(g_selectedTarget);
    }
}

// FUNCTION: 0x0070D170
void GameModeExplore::UpdateHoverObject()
{
    if (g_selectedTarget != 0xffffffff)
        return;
    CCPlaceable *pl;
    CCCreature *creature = g_clientExoApp->GetCreatureById(cursorObject);
    int id = cursorObject;
    CClientExoApp *app = g_clientExoApp;
    pl = app->GetPlaceableById(id);
    if (!creature ||
        ((bool(__thiscall *)(IGUISystem *))(*(void ***)(app = g_clientExoApp)->guiSystem)[71])(app->guiSystem))
    {
        if (pl &&
            !((bool(__thiscall *)(IGUISystem *))(*(void ***)g_clientExoApp->guiSystem)[71])(
                g_clientExoApp->guiSystem) &&
            pl->shownInRoom && IsObjectActive(pl) && pl->interactive)
        {
            SetHoverObject(cursorObject);
            return;
        }
    }
    else
    {
        if (creature->shownInRoom && IsObjectActive(creature) &&
            (!creature->IsDead() || creature->HasLootableBodyBag()))
        {
            if (creature->IsDead() && creature->HasLootableBodyBag())
            {
                SetHoverObject(creature->CGameObject_data.Get());
                return;
            }
            SetHoverObject(cursorObject);
            return;
        }
        SetHoverObject(-1);
        return;
    }
    SetHoverObject(-1);
}

// FUNCTION: 0x0070D2B0
void GameModeExplore::RefreshObjectGlow()
{
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0)
    {
        for (unsigned int i = 0; i < area->objectIds.size(); ++i)
        {
            CCObject *obj = g_clientExoApp->GetObjectById(area->objectIds[i]);
            if (obj != 0 && obj->CanGlow())
                obj->UpdateGlow();
        }
    }
}

// FUNCTION: 0x0070D340
void GameModeExplore::UpdateInteractionMarkers()
{
    unsigned int i;
    CCObject *creature = GetControlledCreature();
    if (creature != 0)
    {
        CCArea *area = creature->Area();
        if (area != 0)
        {
            ECBase::ECDynArray<unsigned int> *ids = &area->objectIds;
            bool d1 = Input::Get()->IsDown(0x2d);
            InteractionFlag d2 = Input::Get()->IsDown(0x2d);
            i = 0;
            if (ids->size() > 0)
                do
                {
                    CCObject *o = g_clientExoApp->GetObjectById((*ids)[i]);
                    if (o != 0)
                        o->UpdateInteractionMarker(d1, d2);
                } while (++i < ids->size());
        }
    }
}

static __forceinline unsigned int *ClearGlowAt(ECBase::ECDynArray<unsigned int> *arr, unsigned int index)
{
    if (arr->RawFirst() != 0)
    {
        if (index < arr->InlineSize())
        {
            return &arr->CheckedAt(index);
        }
    }
    return &ECBase::ECDynArray<unsigned int>::s_default;
}

// FUNCTION: 0x0070D410
void GameModeExplore::ClearAllGlow()
{
    CCObject *obj = GetControlledCreature();
    if (obj != 0)
    {
        CCArea *area = obj->Area();
        if (area != 0)
        {
            for (unsigned int i = 0; i < area->objectIds.size(); ++i)
            {
                CCObject *other = g_clientExoApp->GetObjectById(*ClearGlowAt(&area->objectIds, i));
                if (other != 0)
                {
                    other->SetGlow(0);
                }
            }
        }
    }
}

// FUNCTION: 0x0070D490
void GameModeExplore::TeleportPlayerToCursor()
{
    if (!groundWalkable)
        return;
    World::RaycastHit *hit = cursorHit;
    if (!hit)
        return;
    Math::Vector4f pos;
    pos.x = hit->position.x;
    pos.y = hit->position.y;
    pos.z = hit->position.z;
    CCCreature *obj = g_clientExoApp->GetControlledCreature();
    if (!obj)
        return;
    CCArea *area = obj->Area();
    if (!area)
        return;
    ((EffectsHolder *)(SEffectsHolder *)obj)->RemoveSyncEffects();
    obj->syncAlign.SetRate(0.0f);
    obj->syncAlign.StopPartnerRate();
    obj->ReplayEffectAnimation(1);
    obj->SetPosition(&pos, false);
    obj->QueueJumpToLocation((Vector3f *)&pos, area->CGameObject_data.Get(), 0, 0, 0);
}

// FUNCTION: 0x0070D550
bool GameModeExplore::ValidTarget(void *t, unsigned char flags)
{
    CCObject *target = (CCObject *)t;
    if (target == 0)
        return false;
    int kind = target->objectType;
    if (kind == 6)
    {
        if ((void *)target == g_clientExoApp->GetControlledCreature())
        {
            if ((flags & 1) == 0)
                return false;
        }
        else
        {
            CCCreature *owner = target->GetCreature();
            if (owner->IsDead() != 0)
            {
                if ((flags & 0x40) == 0)
                    return false;
            }
            else
            {
                CCCreature *c = target->GetCreature();
                if (c->isHostile.Get() == 0)
                {
                    if ((flags & 2) == 0)
                        return false;
                }
                else
                {
                    unsigned int id = target->CGameObject_data.Get();
                    if (g_clientExoApp->GetParty()->IsInParty(id) == 1)
                    {
                        if ((flags & 0x80) == 0)
                            return false;
                    }
                    else
                    {
                        c = target->GetCreature();
                        if (c->isHostile.Get() != 0 && (flags & 4) == 0)
                            return false;
                    }
                }
            }
        }
    }
    else if (kind == 10)
    {
        if ((flags & 8) == 0)
            return false;
    }
    else if (kind == 12)
    {
        if ((flags & 0x10) == 0)
            return false;
    }
    return true;
}

// FUNCTION: 0x0070D650
bool GameModeExplore::HandleMessage_ActivateLinearTargetModeMessage(void *message)
{
    unkB8 = 0.0f;
    unkB4 = 0.0f;
    int id = GetTargetingStartObjectId();
    SelectTarget(id);
    return true;
}

// FUNCTION: 0x0070D680
bool GameModeExplore::HandleMessage_ActivateAnalogTargetModeMessage(const ::ActivateAnalogTargetModeMessage &messageRef)
{
    void *message = (void *)&messageRef;
    SelectTarget(GetTargetingStartObjectId());
    return true;
}

// FUNCTION: 0x0070D6A0
bool GameModeExplore::HandleMessage_EnableObjectGlowMessage(const ::EnableObjectGlowMessage &messageRef)
{
    void *message = (void *)&messageRef;
    g_objectGlowEnabled = 1;
    RefreshObjectGlow();
    return true;
}

// FUNCTION: 0x0070D6C0
bool GameModeExplore::HandleMessage_DisableObjectGlowMessage(const ::DisableObjectGlowMessage &messageRef)
{
    void *message = (void *)&messageRef;
    g_objectGlowEnabled = 0;
    RefreshObjectGlow();
    return true;
}

// FUNCTION: 0x0070D6E0
void GameModeExplore::UpdateHighlightedObject()
{
    CCObject *piVar1 = g_clientExoApp->GetObjectById(highlightedObject);
    unsigned int cursor = cursorObject;
    CCObject *piVar2 = g_clientExoApp->GetObjectById(cursor);
    if (piVar1 != piVar2)
    {
        if (piVar1 != 0)
        {
            piVar1->SetHighlighted(false);
            highlightedObject = 0xffffffff;
        }
        if (piVar2 != 0)
        {
            piVar2->SetHighlighted(true);
            unsigned int v = piVar2->CGameObject_data.Get();
            highlightedObject = v;
        }
    }
}

namespace Messages
{
bool Send(Message *message, MessageReceiver *receiver);

}

inline AutoLevelUpMessage::AutoLevelUpMessage(int id) : value(id)
{
}

static __forceinline SmartData::SmartObject *FindTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    return manager->GetObject(manager->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

// FUNCTION: 0x0070D760
void GameModeExplore::AutoLevelUpParty()
{
    CCParty *party = g_clientExoApp->GetParty();
    if (!party)
        return;
    int count = party->GetActiveCount();
    for (int i = 0; i < count; ++i)
    {
        unsigned int id = party->activePartyIds[i];
        CCCreature *creature = g_clientExoApp->GetCreatureById(id);
        if (creature && creature->canLevelUp.Get() && creature->stats.Get() && creature->stats.Get()->GetAutoLevelUp())
        {
            AutoLevelUpMessage message(id);
            Messages::Send(&message, FindTokenObject("GUILevelUp"));
        }
    }
}

// FUNCTION: 0x0070D8D0
void CursorTarget::DeliverTargetEvent(int targetId, void *point)
{
    CCCreature *creature = GetControlledCreature();
    CScriptEvent *evt = new CScriptEvent();
    unsigned int attr = creature->CGameObject_data.Get();
    evt->creator = attr;
    evt->type = scriptArg3;
    evt->SetObject(0, targetId);
    evt->SetVector(0, (Math::Vector4f *)point);
    if (unk68.size() != 0)
    {
        evt->ownScript = unk68;
    }
    g_clientExoApp->aiMaster->DeliverNow(scriptArg4, scriptArg5, 10, evt);
}

// From
// src/GameModes/0x0070D9A0_GameModeExplore_RegisterHandler_FocusCameraOnObject.cpp
// FUNCTION: 0x0070D9A0
void GameModeExplore::RegisterHandler_FocusCameraOnObject()
{
    Handler *h = new Handler();
    if ((FocusCameraOnObject::GetType::s_guard & 1) == 0)
    {
        FocusCameraOnObject::GetType::s_guard = FocusCameraOnObject::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        FocusCameraOnObject::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&FocusCameraOnObject::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070DA30_GameModeExplore_RegisterHandler_SelectNextCharacterMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextCharacterMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070DA30;

template <> inline Handler_0x0070DA30::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectNextCharacterMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070DA30
void GameModeExplore::RegisterHandler_SelectNextCharacterMessage()
{
    Handler_0x0070DA30 *h = new Handler_0x0070DA30();
    if ((SelectNextCharacterMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextCharacterMessage::GetType::s_guard = SelectNextCharacterMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SelectNextCharacterMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070DAC0_GameModeExplore_RegisterHandler_SelectPreviousCharacterMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPreviousCharacterMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070DAC0;

template <> inline Handler_0x0070DAC0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectPreviousCharacterMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070DAC0
void GameModeExplore::RegisterHandler_SelectPreviousCharacterMessage()
{
    Handler_0x0070DAC0 *h = new Handler_0x0070DAC0();
    if ((SelectPreviousCharacterMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousCharacterMessage::GetType::s_guard = SelectPreviousCharacterMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SelectPreviousCharacterMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070DB50_GameModeExplore_RegisterHandler_PerformUseObjectMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformUseObjectMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070DB50;

template <> inline Handler_0x0070DB50::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformUseObjectMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformUseObjectMessage);
}

// FUNCTION: 0x0070DB50
void GameModeExplore::RegisterHandler_PerformUseObjectMessage()
{
    Handler_0x0070DB50 *h = new Handler_0x0070DB50();
    if ((PerformUseObjectMessage::GetType::s_guard & 1) == 0)
    {
        PerformUseObjectMessage::GetType::s_guard = PerformUseObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformUseObjectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&PerformUseObjectMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070DBE0_GameModeExplore_RegisterHandler_ShowAllFloatiesMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ShowAllFloatiesMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070DBE0;

template <> inline Handler_0x0070DBE0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ShowAllFloatiesMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_ShowAllFloatiesMessage);
}

// FUNCTION: 0x0070DBE0
void GameModeExplore::RegisterHandler_ShowAllFloatiesMessage()
{
    Handler_0x0070DBE0 *h = new Handler_0x0070DBE0();
    if ((ShowAllFloatiesMessage::GetType::s_guard & 1) == 0)
    {
        ShowAllFloatiesMessage::GetType::s_guard = ShowAllFloatiesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowAllFloatiesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ShowAllFloatiesMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070DC70_GameModeExplore_RegisterHandler_HideAllFloatiesMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, HideAllFloatiesMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070DC70;

template <> inline Handler_0x0070DC70::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const HideAllFloatiesMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_HideAllFloatiesMessage);
}

// FUNCTION: 0x0070DC70
void GameModeExplore::RegisterHandler_HideAllFloatiesMessage()
{
    Handler_0x0070DC70 *h = new Handler_0x0070DC70();
    if ((HideAllFloatiesMessage::GetType::s_guard & 1) == 0)
    {
        HideAllFloatiesMessage::GetType::s_guard = HideAllFloatiesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideAllFloatiesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&HideAllFloatiesMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070DD00_GameModeExplore_RegisterHandler_CameraZoomInMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CameraZoomInMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070DD00;

template <> inline Handler_0x0070DD00::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const CameraZoomInMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CameraZoomInMessage);
}

// FUNCTION: 0x0070DD00
void GameModeExplore::RegisterHandler_CameraZoomInMessage()
{
    Handler_0x0070DD00 *h = new Handler_0x0070DD00();
    if ((CameraZoomInMessage::GetType::s_guard & 1) == 0)
    {
        CameraZoomInMessage::GetType::s_guard = CameraZoomInMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CameraZoomInMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&CameraZoomInMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070DD90_GameModeExplore_RegisterHandler_CameraZoomOutMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CameraZoomOutMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070DD90;

template <> inline Handler_0x0070DD90::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const CameraZoomOutMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CameraZoomOutMessage);
}

// FUNCTION: 0x0070DD90
void GameModeExplore::RegisterHandler_CameraZoomOutMessage()
{
    Handler_0x0070DD90 *h = new Handler_0x0070DD90();
    if ((CameraZoomOutMessage::GetType::s_guard & 1) == 0)
    {
        CameraZoomOutMessage::GetType::s_guard = CameraZoomOutMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CameraZoomOutMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&CameraZoomOutMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070DE20_GameModeExplore_RegisterHandler_PreMoveCharacterToLocationMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PreMoveCharacterToLocationMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070DE20;

template <> inline Handler_0x0070DE20::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PreMoveCharacterToLocationMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PreMoveCharacterToLocationMessage);
}

// FUNCTION: 0x0070DE20
void GameModeExplore::RegisterHandler_PreMoveCharacterToLocationMessage()
{
    Handler_0x0070DE20 *h = new Handler_0x0070DE20();
    if ((PreMoveCharacterToLocationMessage::GetType::s_guard & 1) == 0)
    {
        PreMoveCharacterToLocationMessage::GetType::s_guard = PreMoveCharacterToLocationMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PreMoveCharacterToLocationMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&PreMoveCharacterToLocationMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070DEB0_GameModeExplore_RegisterHandler_MoveCharacterToLocationMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, MoveCharacterToLocationMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070DEB0;

template <> inline Handler_0x0070DEB0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const MoveCharacterToLocationMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_MoveCharacterToLocationMessage);
}

// FUNCTION: 0x0070DEB0
void GameModeExplore::RegisterHandler_MoveCharacterToLocationMessage()
{
    Handler_0x0070DEB0 *h = new Handler_0x0070DEB0();
    if ((MoveCharacterToLocationMessage::GetType::s_guard & 1) == 0)
    {
        MoveCharacterToLocationMessage::GetType::s_guard = MoveCharacterToLocationMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        MoveCharacterToLocationMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&MoveCharacterToLocationMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070DF40_GameModeExplore_RegisterHandler_ToggleRunWalkMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleRunWalkMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070DF40;

template <> inline Handler_0x0070DF40::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ToggleRunWalkMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070DF40
void GameModeExplore::RegisterHandler_ToggleRunWalkMessage()
{
    Handler_0x0070DF40 *h = new Handler_0x0070DF40();
    if ((ToggleRunWalkMessage::GetType::s_guard & 1) == 0)
    {
        ToggleRunWalkMessage::GetType::s_guard = ToggleRunWalkMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleRunWalkMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ToggleRunWalkMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070DFD0_GameModeExplore_RegisterHandler_ToggleTacticalCameraMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleTacticalCameraMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070DFD0;

template <> inline Handler_0x0070DFD0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ToggleTacticalCameraMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_ToggleTacticalCameraMessage);
}

// FUNCTION: 0x0070DFD0
void GameModeExplore::RegisterHandler_ToggleTacticalCameraMessage()
{
    Handler_0x0070DFD0 *h = new Handler_0x0070DFD0();
    if ((ToggleTacticalCameraMessage::GetType::s_guard & 1) == 0)
    {
        ToggleTacticalCameraMessage::GetType::s_guard = ToggleTacticalCameraMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleTacticalCameraMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ToggleTacticalCameraMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070E060_GameModeExplore_RegisterHandler_SelectPartyMemberIndexMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPartyMemberIndexMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070E060;

template <> inline Handler_0x0070E060::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectPartyMemberIndexMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070E060
void GameModeExplore::RegisterHandler_SelectPartyMemberIndexMessage()
{
    Handler_0x0070E060 *h = new Handler_0x0070E060();
    if ((SelectPartyMemberIndexMessage::GetType::s_guard & 1) == 0)
    {
        SelectPartyMemberIndexMessage::GetType::s_guard = SelectPartyMemberIndexMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPartyMemberIndexMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SelectPartyMemberIndexMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070E0F0_GameModeExplore_RegisterHandler_ToggleFullPartySelectMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleFullPartySelectMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070E0F0;

template <> inline Handler_0x0070E0F0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ToggleFullPartySelectMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070E0F0
void GameModeExplore::RegisterHandler_ToggleFullPartySelectMessage()
{
    Handler_0x0070E0F0 *h = new Handler_0x0070E0F0();
    if ((ToggleFullPartySelectMessage::GetType::s_guard & 1) == 0)
    {
        ToggleFullPartySelectMessage::GetType::s_guard = ToggleFullPartySelectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleFullPartySelectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ToggleFullPartySelectMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070E180_GameModeExplore_RegisterHandler_ToggleHoldPartyMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleHoldPartyMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070E180;

template <> inline Handler_0x0070E180::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ToggleHoldPartyMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070E180
void GameModeExplore::RegisterHandler_ToggleHoldPartyMessage()
{
    Handler_0x0070E180 *h = new Handler_0x0070E180();
    if ((ToggleHoldPartyMessage::GetType::s_guard & 1) == 0)
    {
        ToggleHoldPartyMessage::GetType::s_guard = ToggleHoldPartyMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleHoldPartyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ToggleHoldPartyMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070E210_GameModeExplore_RegisterHandler_SelectPartyMemberUnderCursorMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPartyMemberUnderCursorMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070E210;

template <> inline Handler_0x0070E210::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectPartyMemberUnderCursorMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectPartyMemberUnderCursorMessage);
}

// FUNCTION: 0x0070E210
void GameModeExplore::RegisterHandler_SelectPartyMemberUnderCursorMessage()
{
    Handler_0x0070E210 *h = new Handler_0x0070E210();
    if ((SelectPartyMemberUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        SelectPartyMemberUnderCursorMessage::GetType::s_guard =
            SelectPartyMemberUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPartyMemberUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SelectPartyMemberUnderCursorMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070E2A0_GameModeExplore_RegisterHandler_ShowPartyPickerMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ShowPartyPickerMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070E2A0;

template <> inline Handler_0x0070E2A0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ShowPartyPickerMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameMode::HandleMessage_ShowPartyPickerMessage);
}

// FUNCTION: 0x0070E2A0
void GameModeExplore::RegisterHandler_ShowPartyPickerMessage()
{
    Handler_0x0070E2A0 *h = new Handler_0x0070E2A0();
    if ((ShowPartyPickerMessage::GetType::s_guard & 1) == 0)
    {
        ShowPartyPickerMessage::GetType::s_guard = ShowPartyPickerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowPartyPickerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ShowPartyPickerMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070E330_GameModeExplore_RegisterHandler_CenterOnMainPartyMemberMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CenterOnMainPartyMemberMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070E330;

template <> inline Handler_0x0070E330::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const CenterOnMainPartyMemberMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CenterOnMainPartyMemberMessage);
}

// FUNCTION: 0x0070E330
void GameModeExplore::RegisterHandler_CenterOnMainPartyMemberMessage()
{
    Handler_0x0070E330 *h = new Handler_0x0070E330();
    if ((CenterOnMainPartyMemberMessage::GetType::s_guard & 1) == 0)
    {
        CenterOnMainPartyMemberMessage::GetType::s_guard = CenterOnMainPartyMemberMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CenterOnMainPartyMemberMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&CenterOnMainPartyMemberMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070E3C0_GameModeExplore_RegisterHandler_CenterOnObjectUnderCursorMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CenterOnObjectUnderCursorMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070E3C0;

template <> inline Handler_0x0070E3C0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const CenterOnObjectUnderCursorMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CenterOnObjectUnderCursorMessage);
}

// FUNCTION: 0x0070E3C0
void GameModeExplore::RegisterHandler_CenterOnObjectUnderCursorMessage()
{
    Handler_0x0070E3C0 *h = new Handler_0x0070E3C0();
    if ((CenterOnObjectUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        CenterOnObjectUnderCursorMessage::GetType::s_guard = CenterOnObjectUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CenterOnObjectUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&CenterOnObjectUnderCursorMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070E450_GameModeExplore_RegisterHandler_CenterOnObjectMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CenterOnObjectMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070E450;

template <> inline Handler_0x0070E450::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const CenterOnObjectMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CenterOnObjectMessage);
}

// FUNCTION: 0x0070E450
void GameModeExplore::RegisterHandler_CenterOnObjectMessage()
{
    Handler_0x0070E450 *h = new Handler_0x0070E450();
    if ((CenterOnObjectMessage::GetType::s_guard & 1) == 0)
    {
        CenterOnObjectMessage::GetType::s_guard = CenterOnObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CenterOnObjectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&CenterOnObjectMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070E4E0_GameModeExplore_RegisterHandler_SetQuickslotMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SetQuickslotMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070E4E0;

template <> inline Handler_0x0070E4E0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SetQuickslotMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SetQuickslotMessage);
}

// FUNCTION: 0x0070E4E0
void GameModeExplore::RegisterHandler_SetQuickslotMessage()
{
    Handler_0x0070E4E0 *h = new Handler_0x0070E4E0();
    if ((SetQuickslotMessage::GetType::s_guard & 1) == 0)
    {
        SetQuickslotMessage::GetType::s_guard = SetQuickslotMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetQuickslotMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SetQuickslotMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070E570_GameModeExplore_RegisterHandler_ActivateLinearTargetModeMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ActivateLinearTargetModeMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070E570;

template <> inline Handler_0x0070E570::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ActivateLinearTargetModeMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_ActivateLinearTargetModeMessage);
}

// FUNCTION: 0x0070E570
void GameModeExplore::RegisterHandler_ActivateLinearTargetModeMessage()
{
    Handler_0x0070E570 *h = new Handler_0x0070E570();
    if ((ActivateLinearTargetModeMessage::GetType::s_guard & 1) == 0)
    {
        ActivateLinearTargetModeMessage::GetType::s_guard = ActivateLinearTargetModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ActivateLinearTargetModeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ActivateLinearTargetModeMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070E600_GameModeExplore_RegisterHandler_ActivateAnalogTargetModeMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ActivateAnalogTargetModeMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070E600;

template <> inline Handler_0x0070E600::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const ActivateAnalogTargetModeMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_ActivateAnalogTargetModeMessage);
}

// FUNCTION: 0x0070E600
void GameModeExplore::RegisterHandler_ActivateAnalogTargetModeMessage()
{
    Handler_0x0070E600 *h = new Handler_0x0070E600();
    if ((ActivateAnalogTargetModeMessage::GetType::s_guard & 1) == 0)
    {
        ActivateAnalogTargetModeMessage::GetType::s_guard = ActivateAnalogTargetModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ActivateAnalogTargetModeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ActivateAnalogTargetModeMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070E690_GameModeExplore_RegisterHandler_EnableObjectGlowMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, EnableObjectGlowMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070E690;

template <> inline Handler_0x0070E690::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const EnableObjectGlowMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_EnableObjectGlowMessage);
}

// FUNCTION: 0x0070E690
void GameModeExplore::RegisterHandler_EnableObjectGlowMessage()
{
    Handler_0x0070E690 *h = new Handler_0x0070E690();
    if ((EnableObjectGlowMessage::GetType::s_guard & 1) == 0)
    {
        EnableObjectGlowMessage::GetType::s_guard = EnableObjectGlowMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        EnableObjectGlowMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&EnableObjectGlowMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070E720_GameModeExplore_RegisterHandler_DisableObjectGlowMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, DisableObjectGlowMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070E720;

template <> inline Handler_0x0070E720::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const DisableObjectGlowMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_DisableObjectGlowMessage);
}

// FUNCTION: 0x0070E720
void GameModeExplore::RegisterHandler_DisableObjectGlowMessage()
{
    Handler_0x0070E720 *h = new Handler_0x0070E720();
    if ((DisableObjectGlowMessage::GetType::s_guard & 1) == 0)
    {
        DisableObjectGlowMessage::GetType::s_guard = DisableObjectGlowMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisableObjectGlowMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&DisableObjectGlowMessage::s_classInfo,
                   (unsigned int)h);
}

// FUNCTION: 0x0070E7B0
SmartData::SmartObject *GameModeExplore::Clone()
{
    return new GameModeExplore(*this);
}

// FUNCTION: 0x0070E820
void GameModeExplore::Enter()
{
    GameMode::Enter();
    unk90 = 0;
    unk94 = 0;
    RetargetCamera();
    if (g_clientExoApp->GetModule() != 0)
    {
        if (g_clientExoApp->GetModule()->field_0x498 != 0)
        {
            CCModule *m = g_clientExoApp->GetModule();
            TutorialControl *t = m->field_0x498;
            t->SetEnabled(1);
        }
    }
    {
        ActivateInputMode(0, L"GameModeExplore");
    }
    colorFadeTimer = 0.0f;
    colorFadeActive = 0;
    CCObject *obj = GetControlledCreature();
    if (obj != 0)
    {
        obj->UpdateRoom();
        CCArea *area = obj->GetArea();
        if (area != 0)
        {
            void *room = obj->room;
            area->SetFocusObject(room);
        }
    }
    GameModeController *gmc = g_clientExoApp->gameModeController;
    int prev = gmc->previousMode;
    controlledAttackTarget = -1;
    if (prev != 0 && prev != 1)
    {
        ClearCursorLookTarget();
        s_movePressed = 0;
    }
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        gui->SelectDefaultCharacter();
    }
    if (modeNumber != 1)
    {
        AutoLevelUpParty();
    }
    if (prev == 4 || prev == 5)
    {
        s_postCutsceneInputFilterTimer = 2.0f;
    }
    if (s_postCutsceneInputFilterTimer > 0.0f)
    {
        PushInputMode(L"PostCutsceneInputFilter");
    }
    {
        int key = 0x2c;
        if (IsGlowKeyDown())
        {
            EnableObjectGlowMessage msg;
            HandleMessage_EnableObjectGlowMessage(msg);
        }
    }
    if (g_clientExoApp->GetModule() != 0)
    {
        TutorialControl *t = g_clientExoApp->GetModule()->field_0x498;
        if (t->i88 != 0)
        {
            g_clientExoApp->SetPaused(true, false);
            PushInputMode(L"TrainingTutorialMode");
        }
    }
}

// FUNCTION: 0x0070EAA0
World::RaycastHit *GameModeExplore::PickUnderCursor()
{
    if (IsCursorOverGUI(g_clientExoApp->guiSystem))
        return 0;
    CameraControllerExplore *camera = g_clientExoApp->gameModeController->cameraController;
    bool above = true;
    if (camera && !IsCameraAboveRoofCutoffBool(camera))
        above = false;
    int selected = -1, ground = -1;
    if (!g_clientExoApp->GetControlledCreatureArea())
        return 0;
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    for (int i = 0; i < hitCount; ++i)
    {
        World::RaycastHit *hit = &hits[i];
        if (hit->type == 1)
        {
            int *room = (int *)area->RoomAt(hit);
            if (room && room[0x40] == 0)
            {
                if (above && !hit->isWalkable)
                {
                    ground = i;
                    continue;
                }
                break;
            }
            if (!above || hit->isWalkable)
            {
                ground = i;
                break;
            }
            ground = i;
        }
        else
        {
            if (!g_clientExoApp->GetParty())
                return 0;
            CCParty *party = g_clientExoApp->GetParty();
            if (hit->type != 2)
                goto found;
            CCObject *object = g_clientExoApp->GetObjectById(hit->objectId);
            if (!object)
                goto found;
            if ((!cameraRig || !cameraRig->IsFadedObject((unsigned int &)hit->objectId)) && object->shownInRoom &&
                IsObjectPickable(object))
            {
                CCCreature *creature = object->GetCreature();
                if (!creature)
                    goto interactive;
                if (party->selectedIds.size() == 1)
                {
                    int id = creature->CGameObject_data.Get();
                    if (*(unsigned int *)party->selectedIds.At(0) == (unsigned int)id &&
                        !g_clientExoApp->gameModeController->cameraController->vf3C() && !g_abilityTargeting.attr.Get())
                        continue;
                }
                if (creature->IsDead() != 1 || creature->HasLootableBodyBag())
                {
                    int flags = g_abilityTargeting.GetAimTargetType();
                    if (!(flags & 0x20) || ValidTarget(creature, (unsigned char)flags))
                    {
                        if (!(hit->collisionFlags & 0x20000))
                        {
                        interactive:
                            if (!IsObjectUsableNow(object))
                            {
                                lastPickedObject = -1;
                                return 0;
                            }
                        found:
                            lastPickedObject = hit->objectId;
                            return hit;
                        }
                        if (!creature->IsDead() && (selected == -1 || (unsigned int)hit->objectId == lastPickedObject))
                            selected = i;
                    }
                }
            }
        }
    }
    if (selected != -1)
    {
        World::RaycastHit *hit = &hits[selected];
        lastPickedObject = hit->objectId;
        CCObject *object = g_clientExoApp->GetObjectById(hit->objectId);
        if (object && !IsObjectUsableNow(object))
        {
            lastPickedObject = -1;
            return 0;
        }
        return hit;
    }
    if (ground != -1)
        return &hits[ground];
    lastPickedObject = -1;
    return 0;
}

// FUNCTION: 0x0070EE10
bool GameModeExplore::HandleMessage_SelectNextCreatureTargetMessage(void *message)
{
    AreaObjectsIterator it(g_selectedTarget, (void *)IsCreatureTargetCandidate);
    int target = it.StepSortedTarget(1);
    SelectTarget(target);
    return true;
}

// FUNCTION: 0x0070EE90
bool GameModeExplore::HandleMessage_SelectPreviousCreatureTargetMessage(void *message)
{
    AreaObjectsIterator it(g_selectedTarget, (void *)IsCreatureTargetCandidate);
    int id = it.StepSortedTarget(-1);
    SelectTarget(id);
    return true;
}

// FUNCTION: 0x0070EF10
bool GameModeExplore::HandleMessage_TeleportPlayerMessage(const ::TeleportPlayerMessage &messageRef)
{
    void *message = (void *)&messageRef;
    TeleportPlayerToCursor();
    return true;
}

// FUNCTION: 0x0070EF20
int __cdecl GameModeExplore::IsHostileTargetCandidate(void *object)
{
    int kind = GetPrimaryActionKind(object);
    const float dist = World::DistanceToCamera(static_cast<CCObject *>(object));
    if (kind != 0 && ((CCObject *)object)->shownInRoom != 0)
    {
        if (IsObjectActive((CCObject *)object))
        {
            double d = dist;
            double radius = ((Stub *)&s_targetRadius)->GetFloat_0xC();
            if (d <= radius)
            {
                if (IsObjectOnScreen(object, 0, 0, 0))
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x0070EFA0
int __cdecl GameModeExplore::IsUsableObjectCandidate(void *object)
{
    int kind = GetPrimaryActionKind(object);
    float dist = World::DistanceToCamera(static_cast<CCObject *>(object));
    if (kind != 0 && ((CCObject *)object)->objectType != 6 && ((CCObject *)object)->shownInRoom != 0)
    {
        if (IsObjectActive((CCObject *)object))
        {
            if ((double)dist <= ((Stub *)&s_targetRadius)->GetFloat_0xC())
            {
                if (IsObjectOnScreen(object, 0, 0, 0))
                {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x0070F030
bool GameModeExplore::AimRecordValid(World::RaycastHit *record, unsigned char flags)
{
    if (record != 0)
    {
        if (record->type != 0)
        {
            if (record->type == 1 && record->isWalkable != 0)
            {
                unsigned char bits = (unsigned char)(flags >> 5);
                return bits & record->type;
            }
            if (record->type == 2)
            {
                CCObject *object = g_clientExoApp->GetObjectById(record->objectId);
                return ValidTarget(object, flags);
            }
        }
    }
    return false;
}

// FUNCTION: 0x0070F090
bool GameModeExplore::AimObjectValid(unsigned int id, unsigned int arg)
{
    return ValidTarget(g_clientExoApp->GetObjectById(id), (unsigned char)arg);
}

// From
// src/GameModes/0x0070F0C0_GameModeExplore_RegisterHandler_SelectNextCreatureTargetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextCreatureTargetMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070F0C0;

template <> inline Handler_0x0070F0C0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectNextCreatureTargetMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectNextCreatureTargetMessage);
}

// FUNCTION: 0x0070F0C0
void GameModeExplore::RegisterHandler_SelectNextCreatureTargetMessage()
{
    Handler_0x0070F0C0 *h = new Handler_0x0070F0C0();
    if ((SelectNextCreatureTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextCreatureTargetMessage::GetType::s_guard = SelectNextCreatureTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCreatureTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SelectNextCreatureTargetMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070F150_GameModeExplore_RegisterHandler_SelectPreviousCreatureTargetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPreviousCreatureTargetMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070F150;

template <> inline Handler_0x0070F150::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectPreviousCreatureTargetMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectPreviousCreatureTargetMessage);
}

// FUNCTION: 0x0070F150
void GameModeExplore::RegisterHandler_SelectPreviousCreatureTargetMessage()
{
    Handler_0x0070F150 *h = new Handler_0x0070F150();
    if ((SelectPreviousCreatureTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousCreatureTargetMessage::GetType::s_guard =
            SelectPreviousCreatureTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCreatureTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SelectPreviousCreatureTargetMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x0070F1E0_GameModeExplore_RegisterHandler_TeleportPlayerMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, TeleportPlayerMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x0070F1E0;

template <> inline Handler_0x0070F1E0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const TeleportPlayerMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_TeleportPlayerMessage);
}

// FUNCTION: 0x0070F1E0
void GameModeExplore::RegisterHandler_TeleportPlayerMessage()
{
    Handler_0x0070F1E0 *h = new Handler_0x0070F1E0();
    if ((TeleportPlayerMessage::GetType::s_guard & 1) == 0)
    {
        TeleportPlayerMessage::GetType::s_guard = TeleportPlayerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        TeleportPlayerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&TeleportPlayerMessage::s_classInfo,
                   (unsigned int)h);
}

// FUNCTION: 0x0070F270
void GameModeExplore::UpdateCursor()
{
    CastCursorRay();
    World::RaycastHit *hit = PickUnderCursor();
    cursorObject = -1;
    cursorHit = 0;
    groundWalkable = false;
    int id = s_guiTargetedPlayer.Get();
    if (id != 0 && id != -1)
    {
        cursorObject = id;
        return;
    }
    if (hit != 0)
    {
        if (hit->type == 2)
        {
            cursorObject = hit->objectId;
            return;
        }
        if (hit->type == 1)
        {
            cursorHit = hit;
            groundWalkable = CanMoveTo(hit);
        }
    }
}

// FUNCTION: 0x0070F2F0
int GameModeExplore::GetHostileTargetOfCreature(void *creature)
{
    CCCreature *obj = (CCCreature *)creature;
    unsigned int id = 0xffffffff;
    if (obj->IsDead() != 0)
    {
        return -1;
    }
    ECStack<int> *list = (ECStack<int> *)&obj->commandQueue;
    if (!obj->commandQueue.empty())
    {
        ECBase::ECList<int>::Cursor it;
        int *p = list->Top(&it);
        Command *cmd = (Command *)*p;
        if (it.second)
        {
            do
            {
                if (cmd != 0 && (cmd->type == 1 || cmd->type == 0x19))
                {
                    CDataArrays *arr = cmd->data;
                    unsigned int objId = arr->GetObject(0);
                    CCCreature *c = g_clientExoApp->GetCreatureById(objId);
                    if (c != 0)
                    {
                        if (c->isHostile.Get())
                        {
                            id = objId;
                            if (objId != 0xffffffff)
                            {
                                goto done;
                            }
                            break;
                        }
                    }
                }
                p = list->GetPrev(&it);
                cmd = (Command *)*p;
            } while (it.second);
        }
    }
    Command *cmd2 = obj->GetCurrentCommand();
    if (cmd2 != 0 && (cmd2->type == 1 || cmd2->type == 0x19))
    {
        CDataArrays *arr2 = cmd2->data;
        unsigned int id2 = arr2->GetObject(0);
        CCCreature *c2 = g_clientExoApp->GetCreatureById(id2);
        if (c2 != 0 && c2->isHostile.Get())
        {
            id = id2;
        }
    }
done:
    return id;
} // HACK(0x0070F2F0): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

// FUNCTION: 0x0070F400
bool GameModeExplore::HandleMessage_SelectNextHostileTargetMessage(const ::SelectNextHostileTargetMessage &messageRef)
{
    void *message = (void *)&messageRef;
    AreaObjectsIterator it(g_selectedTarget, (void *)IsHostileTargetCandidate);
    int t = ((TargetIterator *)&it)->StepSortedTarget(1);
    SelectTarget(t);
    return true;
}

// FUNCTION: 0x0070F480
bool GameModeExplore::HandleMessage_SelectPreviousHostileTargetMessage(
    const ::SelectPreviousHostileTargetMessage &messageRef)
{
    void *message = (void *)&messageRef;
    AreaObjectsIterator it(g_selectedTarget, (void *)IsHostileTargetCandidate);
    int target = it.StepSortedTarget(-1);
    SelectTarget(target);
    return true;
}

// FUNCTION: 0x0070F500
bool GameModeExplore::HandleMessage_SelectNextUsableObjectMessage(void *message)
{
    AreaObjectsIterator it(g_selectedTarget, (void *)IsUsableObjectCandidate);
    int target = it.StepSortedTarget(1);
    SelectTarget(target);
    return true;
}

// FUNCTION: 0x0070F580
bool GameModeExplore::HandleMessage_SelectPreviousUsableObjectMessage(void *message)
{
    AreaObjectsIterator it(g_selectedTarget, (void *)&GameModeExplore::IsUsableObjectCandidate);
    int id = ((TargetIterator *)&it)->StepSortedTarget(-1);
    SelectTarget(id);
    return true;
}

// FUNCTION: 0x0070F600
void GameModeExplore::UpdateCursorShape(float dt)
{
    if (Input::Get()->IsDown(0x10) && g_clientExoApp->GetGameModeController()->cameraController->vf44())
    {
        if (g_clientExoApp->GetGameModeController()->cameraController->IsPanDragging())
        {
            SetGuiCursor(g_clientExoApp->guiSystem, L"panning");
        }
        else
        {
            SetGuiCursor(g_clientExoApp->guiSystem, L"panning1");
        }
        return;
    }
    unsigned obj = cursorObject;
    if (IsCursorOverGUI(g_clientExoApp->guiSystem) && obj == 0xffffffff)
    {
        ClearCursorLookTarget();
        if (g_abilityTargeting.attr.Get())
        {
            SetGuiCursor(g_clientExoApp->guiSystem, L"standard_targeting");
        }
        else
        {
            SetGuiCursor(g_clientExoApp->guiSystem, L"");
        }
        return;
    }
    World::RaycastHit *record = cursorHit;
    if (Input::Get()->IsDown(0x4b))
    {
        SetGuiCursor(g_clientExoApp->guiSystem, L"standard_pressed");
        return;
    }
    if (g_abilityTargeting.attr.Get())
    {
        if (AimRecordValid(record, (unsigned char)g_abilityTargeting.GetAimTargetType()))
        {
            switch (g_abilityTargeting.shape)
            {
            case 0:
                if (Input::Get()->IsDown(0x4a))
                {
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_creature_pressed");
                }
                else
                {
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_creature");
                }
                break;
            case 1:
                if (Input::Get()->IsDown(0x4a))
                {
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_circle_pressed");
                }
                else
                {
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_circle");
                }
                break;
            case 2:
                if (obj == 0xffffffff)
                {
                    if (Input::Get()->IsDown(0x4a))
                    {
                        SetGuiCursor(g_clientExoApp->guiSystem, L"target_cone_pressed");
                    }
                    else
                    {
                        SetGuiCursor(g_clientExoApp->guiSystem, L"target_cone");
                    }
                }
                else
                {
                    if (Input::Get()->IsDown(0x4a))
                    {
                        SetGuiCursor(g_clientExoApp->guiSystem, L"target_creature_pressed");
                    }
                    else
                    {
                        SetGuiCursor(g_clientExoApp->guiSystem, L"target_creature");
                    }
                }
                break;
            }
        }
        else if (AimObjectValid(obj, g_abilityTargeting.GetAimTargetType()))
        {
            switch (g_abilityTargeting.shape)
            {
            case 0:
                if (Input::Get()->IsDown(0x4a))
                {
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_creatureLock_pressed");
                }
                else
                {
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_creatureLock");
                }
                break;
            case 1:
                if (Input::Get()->IsDown(0x4a))
                {
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_creatureLock_pressed");
                }
                else
                {
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_creatureLock");
                }
                break;
            case 2:
                if (obj == 0xffffffff)
                {
                    if (Input::Get()->IsDown(0x4a))
                    {
                        SetGuiCursor(g_clientExoApp->guiSystem, L"target_creatureLock_pressed");
                    }
                    else
                    {
                        SetGuiCursor(g_clientExoApp->guiSystem, L"target_creatureLock");
                    }
                }
                else
                {
                    if (Input::Get()->IsDown(0x4a))
                    {
                        SetGuiCursor(g_clientExoApp->guiSystem, L"target_creatureLock_pressed");
                    }
                    else
                    {
                        SetGuiCursor(g_clientExoApp->guiSystem, L"target_creatureLock");
                    }
                }
                break;
            }
        }
        else
        {
            switch (g_abilityTargeting.shape)
            {
            case 0:
                if (Input::Get()->IsDown(0x4a))
                {
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_creature_invalid_pressed");
                }
                else
                {
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_creature_invalid");
                }
                break;
            case 1:
                if (Input::Get()->IsDown(0x4a))
                {
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_circle_invalid_pressed");
                }
                else
                {
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_circle_invalid");
                }
                break;
            case 2:
                if (Input::Get()->IsDown(0x4a))
                {
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_cone_invalid_pressed");
                }
                else
                {
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_cone_invalid");
                }
                break;
            }
        }
    }
    else if (obj != 0xffffffff)
    {
        CCObject *object = g_clientExoApp->GetObjectById(obj);
        if (!object)
            return;
        if (obj == cursorLookTarget)
        {
            if (cursorLookDelay > 0)
            {
                int elapsed = (int)(dt * 1000.0);
                cursorLookDelay = (cursorLookDelay - elapsed < 0) ? 0 : cursorLookDelay - elapsed;
            }
            else if (!cursorLookDelay)
            {
                CCCreature *creature = GetControlledCreature();
                if (creature)
                    creature->SetLookAtTarget(cursorLookTarget, 2);
                cursorLookDelay = -1;
            }
        }
        else
        {
            cursorLookTarget = obj;
            CCCreature *creature = object->GetCreature();
            if (creature && creature->stealthMode)
                ClearCursorLookTarget();
            else
            {
                unsigned max = (unsigned)CRules::GetGlobalFloat(8, 0x3fc13de1, 0.0f);
                unsigned delay = RandomBelow(max - (unsigned)CRules::GetGlobalFloat(7, 0x3fc13de1, 0.0f));
                delay += (unsigned)CRules::GetGlobalFloat(7, 0x3fc13de1, 0.0f);
                cursorLookDelay = delay;
            }
        }
        ECBase::ECString text;
        GetObjectCursorName(object, &text);
        g_clientExoApp->guiSystem->SetCursor(&text);
    }
    else
    {
        if (groundWalkable && cursorHit)
        {
            ClearCursorLookTarget();
            if (s_movePressed)
            {
                SetGuiCursor(g_clientExoApp->guiSystem, L"standard_pressed");
            }
            else
            {
                SetGuiCursor(g_clientExoApp->guiSystem, L"standard");
            }
        }
        else
        {
            ClearCursorLookTarget();
            if (g_abilityTargeting.attr.Get())
            {
                switch (g_abilityTargeting.shape)
                {
                case 0:
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_creature_invalid");
                    break;
                case 1:
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_circle_invalid");
                    break;
                case 2:
                    SetGuiCursor(g_clientExoApp->guiSystem, L"target_cone_invalid");
                    break;
                }
            }
            else
            {
                SetGuiCursor(g_clientExoApp->guiSystem, L"invalid_move");
            }
        }
    }
}

// Note: 0x00710120 GameModeExplore::UpdateInputContext remains standalone in
// src/GameModes/0x00710120_GameModeExplore_UpdateInputContext.cpp (not yet
// matched).

// From
// src/GameModes/0x00710920_GameModeExplore_RegisterHandler_SelectNextHostileTargetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextHostileTargetMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x00710920;

template <> inline Handler_0x00710920::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectNextHostileTargetMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectNextHostileTargetMessage);
}

// FUNCTION: 0x00710120
void GameModeExplore::UpdateInputContext()
{
    CClientExoApp *app = g_clientExoApp;
    GameModeController *modes = app->gameModeController;
    CameraControllerExplore *camera = modes->cameraController;
    if (camera->lookLatched == 1)
    {
        s_movePressed = false;
        ActivateInputModeLocal(L"CursorLookMode");
        return;
    }
    if (s_dragSelecting)
    {
        s_movePressed = false;
        ActivateInputModeLocal(L"DragSelectMode");
        return;
    }
    if (g_abilityTargeting.attr.Get())
        s_movePressed = false;
    unsigned int id = cursorObject;
    CCObject *object = app->GetObjectById(id);
    IGUISystem *gui = g_clientExoApp->guiSystem;
    World::RaycastHit *record = cursorHit;
    if (IsCursorOverGUI(gui) && !object)
    {
        if (g_abilityTargeting.attr.Get())
            ActivateInputModeLocal(L"TargetingModeOverGUI");
        else
            ActivateInputModeLocal(L"CursorOverGUI");
    }
    else if (g_abilityTargeting.attr.Get())
    {
        if (AimRecordValid(record, (unsigned char)g_abilityTargeting.GetAimTargetType()) ||
            ValidTarget(object, (unsigned char)g_abilityTargeting.GetAimTargetType()))
            ActivateInputModeLocal(L"TargetingModeOverValidTarget");
        else
            ActivateInputModeLocal(L"TargetingModeOverInvalidTarget");
    }
    else if (object)
    {
        switch (object->objectType)
        {
        case 6:
            if ((void *)object == g_clientExoApp->GetControlledCreature())
            {
                if (!IsCursorOverGUI(g_clientExoApp->guiSystem))
                    ActivateInputModeLocal(L"CursorOverPartyMember");
                else
                    ActivateInputModeTemp(2, L"CursorOverPortrait");
            }
            else if (object->GetCreature()->IsDead())
                ActivateInputModeTemp(2, L"CursorOverUsableObject");
            else if (g_clientExoApp->GetParty()->IsInParty(object->CGameObject_data.Get()) == 1)
            {
                if (!IsCursorOverGUI(g_clientExoApp->guiSystem))
                    ActivateInputModeTemp(2, L"CursorOverPartyMember");
                else
                    ActivateInputModeTemp(2, L"CursorOverPortrait");
            }
            else
            {
                CCCreature *creature = object->GetCreature();
                if (!creature->isHostile.Get())
                    ActivateInputModeTemp(2, L"CursorOverFriendlyNPC");
                else
                {
                    CCCreature *creature2 = object->GetCreature();
                    if (creature2->isHostile.Get())
                        ActivateInputModeTemp(2, L"CursorOverHostileNPC");
                    else
                        ActivateInputModeTemp(2, L"CursorOverNull");
                }
            }
            break;
        case 7:
            ActivateInputModeTemp(2, L"CursorOverNull");
            break;
        case 10:
            if (object->interactive)
                ActivateInputModeTemp(2, L"CursorOverUsableObject");
            else
                ActivateInputModeTemp(2, L"CursorOverNull");
            break;
        case 8:
            ActivateInputModeTemp(2, L"CursorOverNull");
            break;
        default:
            ActivateInputModeTemp(2, L"CursorOverNull");
            break;
        }
    }
    else if (groundWalkable && cursorHit)
        ActivateInputModeTemp(2, L"CursorOverStaticGeometry");
    else
        ActivateInputModeTemp(2, L"CursorOverNull");
    if (!groundWalkable || !cursorHit)
        s_movePressed = false;
}

// FUNCTION: 0x00710920
void GameModeExplore::RegisterHandler_SelectNextHostileTargetMessage()
{
    Handler_0x00710920 *h = new Handler_0x00710920();
    if ((SelectNextHostileTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextHostileTargetMessage::GetType::s_guard = SelectNextHostileTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextHostileTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SelectNextHostileTargetMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x007109B0_GameModeExplore_RegisterHandler_SelectPreviousHostileTargetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPreviousHostileTargetMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x007109B0;

template <> inline Handler_0x007109B0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectPreviousHostileTargetMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectPreviousHostileTargetMessage);
}

// FUNCTION: 0x007109B0
void GameModeExplore::RegisterHandler_SelectPreviousHostileTargetMessage()
{
    Handler_0x007109B0 *h = new Handler_0x007109B0();
    if ((SelectPreviousHostileTargetMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousHostileTargetMessage::GetType::s_guard = SelectPreviousHostileTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousHostileTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SelectPreviousHostileTargetMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x00710A40_GameModeExplore_RegisterHandler_SelectNextUsableObjectMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextUsableObjectMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x00710A40;

template <> inline Handler_0x00710A40::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectNextUsableObjectMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectNextUsableObjectMessage);
}

// FUNCTION: 0x00710A40
void GameModeExplore::RegisterHandler_SelectNextUsableObjectMessage()
{
    Handler_0x00710A40 *h = new Handler_0x00710A40();
    if ((SelectNextUsableObjectMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextUsableObjectMessage::GetType::s_guard = SelectNextUsableObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextUsableObjectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SelectNextUsableObjectMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x00710AD0_GameModeExplore_RegisterHandler_SelectPreviousUsableObjectMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectPreviousUsableObjectMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x00710AD0;

template <> inline Handler_0x00710AD0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectPreviousUsableObjectMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectPreviousUsableObjectMessage);
}

// FUNCTION: 0x00710AD0
void GameModeExplore::RegisterHandler_SelectPreviousUsableObjectMessage()
{
    Handler_0x00710AD0 *h = new Handler_0x00710AD0();
    if ((SelectPreviousUsableObjectMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousUsableObjectMessage::GetType::s_guard = SelectPreviousUsableObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousUsableObjectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SelectPreviousUsableObjectMessage::s_classInfo,
                   (unsigned int)h);
}

// FUNCTION: 0x00710B60
int GameModeExplore::GetHostileTargetOfCreatureId(int id)
{
    void *creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0)
    {
        return GetHostileTargetOfCreature(creature);
    }
    return -1;
}

__forceinline Math::Sphere::Sphere(const void *position, const void *extent)
{
    const Math::Vector4f &c = *static_cast<const Math::Vector4f *>(position);
    center.x = c.x;
    center.y = c.y;
    center.z = c.z;
    radius = *static_cast<const float *>(extent);
}

// FUNCTION: 0x00710B90
void GameModeExplore::MarkAimedArea()
{
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    if (!area)
        return;

    unsigned id = cursorObject;
    World::RaycastHit *hit = cursorHit;
    bool valid = g_abilityTargeting.shape && (AimObjectValid(id, g_abilityTargeting.GetAimTargetType()) ||
                                              AimRecordValid(hit, g_abilityTargeting.GetAimTargetType()));

    ECBase::ECDynArray<unsigned> &ids = area->objectIds;
    for (unsigned i = 0; i < ids.size(); ++i)
    {
        CCObject *object = g_clientExoApp->GetObjectById(ids[i]);
        if (valid && object->objectType != DAT_00B593FC && IsInsideAimedArea(object, g_abilityTargeting))
        {
            if (object->unk42E == 1)
                continue;
            object->unk42E = 1;
        }
        else
        {
            if (!object->unk42E)
                continue;
            object->unk42E = 0;
        }
        object->UpdateGlow();
    }

    if (!valid)
        return;
    float radius = g_abilityTargeting.size;
    if (g_abilityTargeting.shape == 2)
        radius = g_abilityTargeting.length;
    float expanded = static_cast<float>(radius + 5.0);
    Math::Sphere sphere(&g_abilityTargeting.center, &expanded);
    IRoomLayout *room = reinterpret_cast<IRoomLayout *>(area->RoomAt(&g_abilityTargeting.center));
    if (!room)
        return;

    std::vector<CreatureTreeEntry> *entries = area->SpatialQuerySphere(reinterpret_cast<int>(&room->masks), &sphere);
    const unsigned count = entries->size();
    const CreatureTreeEntry *first = entries->size() ? &*entries->begin() : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        CCCreature *object = first[i].creature;
        if (object && IsInsideAimedArea(object, g_abilityTargeting) && object->interactive &&
            object != g_clientExoApp->GetControlledCreature() && object->unk42E != 1)
        {
            object->unk42E = 1;
            object->UpdateGlow();
        }
    }
}

// FUNCTION: 0x00710F80
void GameModeExplore::UpdateAim()
{
    GameModeExplore *savedThis = this;
    unsigned id = cursorObject;
    World::RaycastHit *record = cursorHit;
    bool valid = AimObjectValid(id, g_abilityTargeting.GetAimTargetType()) ||
                 AimRecordValid(record, (unsigned char)g_abilityTargeting.GetAimTargetType());
    if (g_abilityTargeting.shape && valid)
    {
        __declspec(align(16)) Math::Vector4f pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        bool outOfReach = false;
        CCObject *object = g_clientExoApp->GetObjectById(id);
        if (object)
            *(__m128 *)&pos = *(__m128 *)&object->position;
        else if (record)
            *(__m128 *)&pos = *(__m128 *)&record->position;
        CCCreature *creature = g_clientExoApp->GetControlledCreature();
        if (creature)
        {
            if (g_abilityTargeting.ability && g_abilityTargeting.shape == 1)
            {
                int rangeRow;
                g_rules->GetInt(1, g_abilityTargeting.ability, 0x81f2a384, &rangeRow);
                float range = 0.0f;
                g_rules->GetFloat(0x86, rangeRow, 0x45bd822c, &range);
                range = ClampReach60(creature, range);
                _ReadWriteBarrier();
                if (Math::Vector4f::Distance2D(&pos, &creature->position) > range)
                    outOfReach = true;
                else
                    outOfReach = false;
            }
            else if (g_abilityTargeting.scriptRequest)
                outOfReach = false;
            if (g_abilityTargeting.shape == 1)
            {
                *(__m128 *)&g_abilityTargeting.center = *(__m128 *)&pos;
                reinterpret_cast<const Vector3 &>(Vector3f::Zero());
            }
            else
            {
                if (g_abilityTargeting.shape == 2 && object && outOfReach)
                {
                    VfxManager::Get()->Remove(g_aimRing, false);
                    g_aimRing = -1;
                    MarkAimedArea();
                    return;
                }
                *(__m128 *)&g_abilityTargeting.center = *(__m128 *)&creature->position;
                pos.z = g_abilityTargeting.center.z;
                __declspec(align(16)) Math::Vector4f difference;
                *(__m128 *)&difference = _mm_sub_ps(*(__m128 *)&g_abilityTargeting.center, *(__m128 *)&pos);
                *(__m128 *)&g_abilityTargeting.direction =
                    *(__m128 *)Vector3::Normalized((Vector3 *)&pos, (const Vector3 *)&difference);
            }
        }
        int effect = AimRingEffect(g_abilityTargeting.shape, outOfReach);
        bool remake = true;
        CCVisualEffect *visual = VfxManager::Get()->Find(g_aimRing);
        if (g_aimRing != -1 && !g_aimRemake && visual)
            remake = effect != visual->row;
        g_aimRemake = false;
        if (remake)
        {
            float scale;
            if (g_abilityTargeting.areaRow == 0)
            {
                if (g_abilityTargeting.shape == 1)
                {
                    if (g_abilityTargeting.ability)
                        g_rules->GetFloat(1, g_abilityTargeting.ability, 0x5e269fd0, &g_abilityTargeting.size);
                    scale = (float)(g_abilityTargeting.size / 10.0);
                }
                else if (g_abilityTargeting.shape == 2)
                {
                    if (g_abilityTargeting.ability)
                    {
                        g_rules->GetFloat(1, g_abilityTargeting.ability, 0x5e269fd0, &g_abilityTargeting.size);
                        g_rules->GetFloat(1, g_abilityTargeting.ability, 0x750bcc13, &g_abilityTargeting.length);
                    }
                    scale = (float)(g_abilityTargeting.length / 10.0);
                }
                else
                {
                    scale = 1.0f;
                    g_abilityTargeting.size = 10.0f;
                    g_abilityTargeting.length = 10.0f;
                    goto placeRing;
                }
            }
            else
            {
                if (g_abilityTargeting.ability)
                {
                    C2DASource *table = g_rules->gdaStore->FindTable(0x60);
                    if (table)
                        table->GetFloatByRowId(g_abilityTargeting.areaRow, 0xae283c02, &g_abilityTargeting.size);
                }
                scale = (float)(g_abilityTargeting.size / 10.0);
            }
            if (scale == 0.0f)
            {
                g_abilityTargeting.size = 10.0f;
                g_abilityTargeting.length = 10.0f;
                scale = 1.0f;
            }
        placeRing:
            if (g_aimRing != -1)
                VfxManager::Get()->Remove(g_aimRing, false);
            CCArea *area = g_clientExoApp->GetControlledCreatureArea();
            CCCreature *controlled = g_clientExoApp->GetControlledCreature();
            if (area && controlled)
            {
                ScopedVisualEffectParams params;
                params.f0 = effect;
                params.owner = controlled->areaId;
                params.scale = scale;
                g_aimRing = VfxManager::Get()->Place(&params, g_aimRing, 2, &g_abilityTargeting.center,
                                                     &g_abilityTargeting.direction, 0);
            }
        }
        else if (visual)
        {
            ((CCObject *)visual)->SetPosition(&g_abilityTargeting.center, false);
            if (g_abilityTargeting.shape == 2)
            {
                typedef void(__thiscall * SetOrientFn)(void *, const Math::Vector4f *);
                ((SetOrientFn)(*(void ***)visual)[0x1c0 / 4])(visual, &g_abilityTargeting.direction);
            }
        }
        savedThis->MarkAimedArea();
        return;
    }
    else
    {
        if (g_aimRing == -1)
            return;
        VfxManager::Get()->Remove(g_aimRing, false);
        g_aimRing = -1;
    }
    MarkAimedArea();
}

// FUNCTION: 0x007113F0
void GameModeExplore::EndTargeting()
{
    g_abilityTargeting.ResetAbilityTargeting();
    UpdateAim();
    SetGuiCursor(g_clientExoApp->guiSystem, L"standard");
}

// FUNCTION: 0x00711480
void GameModeExplore::Leave(int arg)
{
    if (arg != 3)
    {
        bool skip = false;
        if (arg == 9)
        {
            GameModeController *gmc = g_clientExoApp->gameModeController;
            GameMode *mode = gmc->modes[9];
            if (mode->GetLoadKind() == 3)
                skip = true;
        }
        if (!skip)
        {
            if (g_clientExoApp->GetModule() != 0)
            {
                if (g_clientExoApp->GetModule()->field_0x498 != 0)
                {
                    TutorialControl *t = g_clientExoApp->GetModule()->field_0x498;
                    t->SetEnabled(0);
                }
            }
        }
    }
    {
        DeactivateInputMode(0, L"GameModeExplore");
    }
    if (arg != 0 && arg != 1)
    {
        ClearCursorLookTarget();
        EndTargeting();
    }
    GameModeController *gmc2 = g_clientExoApp->gameModeController;
    gmc2->cameraController->vf18();
    CCCreature *creature = GetControlledCreature();
    if (creature != 0)
    {
        creature->SetLookAtOffset(0.0f, 0.0f);
    }
    ClearAllGlow();
    SetHoverObject(-1);
    if (g_clientExoApp != 0)
    {
        IGUISystem *gui = g_clientExoApp->guiSystem;
        if (gui != 0 && gui->GetSelectionBox() != 0)
        {
            ((GraphicsStructures::SelectionBox *)g_clientExoApp->guiSystem->GetSelectionBox())->visible = false;
        }
    }
    {
        DisableObjectGlowMessage msg;
        HandleMessage_DisableObjectGlowMessage(msg);
    }
    {
        PopInputMode(L"PostCutsceneInputFilter");
    }
    GameMode::Leave(arg);
}

// FUNCTION: 0x00711680
void GameModeExplore::UseAbility(int a, int b, int c, int d, int e)
{
    typedef void(__thiscall * UseAbilityFn)(void *, int, int, int, int, int);
    ((UseAbilityFn)&Orders::UseAbility)((void *)g_clientExoApp->gameModeController->field_0xAC, a, b, c, d, e);
    EndTargeting();
}

// FUNCTION: 0x007116C0
bool GameModeExplore::HandleMessage_PerformAbilityOnTargetUnderCursorMessage(void *message)
{
    CCObject *object;
    __declspec(align(16)) Math::Vector4f diff;
    __declspec(align(16)) Math::Vector4f point;
    struct
    {
        int range;
        float radius;
    } values;
    object = g_clientExoApp->GetObjectById(s_guiTargetedPlayer.Get());
    if (object != 0)
    {
        if (ValidTarget(object, (unsigned char)g_abilityTargeting.GetAimTargetType()))
        {
            int ability = g_abilityTargeting.ability;
            if (ability != 0)
            {
                point.x = 0.0f;
                point.y = 0.0f;
                point.z = 0.0f;
                UseAbility(ability, g_abilityTargeting.caster, g_abilityTargeting.item, object->CGameObject_data.Get(),
                           (int)&point);
                return true;
            }
            if (g_abilityTargeting.scriptRequest == 0)
                return true;
            g_abilityTargeting.DeliverTargetEvent(object->CGameObject_data.Get(), &object->position);
            EndTargeting();
            return true;
        }
        return true;
    }

    int cursorObj = cursorObject;
    World::RaycastHit *hit = cursorHit;
    if (cursorObj != -1)
    {
        int aim2 = g_abilityTargeting.GetAimTargetType();
        if (AimObjectValid(cursorObj, aim2))
        {
            int ability2 = g_abilityTargeting.ability;
            if (ability2 != 0)
            {
                point.x = 0.0f;
                point.y = 0.0f;
                point.z = 0.0f;
                UseAbility(ability2, g_abilityTargeting.caster, g_abilityTargeting.item, cursorObj, (int)&point);
            }
            else if (g_abilityTargeting.scriptRequest != 0)
            {
                CCObject *o = g_clientExoApp->GetObjectById(cursorObj);
                if (o != 0)
                {
                    g_abilityTargeting.DeliverTargetEvent(cursorObj, &o->position);
                    EndTargeting();
                }
            }
        }
    }

    if (hit == 0)
        return true;
    point.x = hit->position.x;
    point.y = hit->position.y;
    point.z = hit->position.z;
    if (g_abilityTargeting.shape == 2)
    {
        g_rules->GetInt(1, g_abilityTargeting.ability, 0x81f2a384, &values.range);
        g_rules->GetFloat(0x86, values.range, 0x45bd822c, &values.radius);
        CCObject *o = g_clientExoApp->GetObjectById(g_abilityTargeting.caster);
        if (o != 0)
        {
            Math::Vector4f *p = &o->position;
            if (Math::Vector4f::Distance2D(&point, p) > values.radius)
            {
                *(__m128 *)&diff = _mm_sub_ps(*(__m128 *)&point, *(__m128 *)p);
                __declspec(align(16)) Vector3 norm;
                *(__m128 *)&point = _mm_add_ps(
                    _mm_load_ps((const float *)p),
                    _mm_load_ps((const float *)((Math::Vector4f *)Vector3::Scale3(
                        &diff, (const float *)Vector3::Normalized(&norm, (const Vector3 *)&diff), values.radius))));
            }
        }
    }
    if (g_abilityTargeting.ability != 0)
    {
        UseAbility(g_abilityTargeting.ability, g_abilityTargeting.caster, g_abilityTargeting.item, -1, (int)&point);
        return true;
    }
    if (g_abilityTargeting.scriptRequest == 0)
        return true;
    g_abilityTargeting.DeliverTargetEvent(-1, &point);
    EndTargeting();
    return true;
}

// FUNCTION: 0x00711940
bool GameModeExplore::HandleMessage_PerformAbilityOnPlayerMessage(void *message)
{
    CCObject *obj = g_clientExoApp->GetObjectById(((PerformAbilityOnPlayerMessage *)message)->field4);
    int aim = g_abilityTargeting.GetAimTargetType();
    if (ValidTarget(obj, aim))
    {
        int ability = g_abilityTargeting.ability;
        if (ability != 0)
        {
            Vector3f v;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            UseAbility(ability, g_abilityTargeting.caster, g_abilityTargeting.item, obj->CGameObject_data.Get(),
                       (int)&v);
            return true;
        }
        if (g_abilityTargeting.scriptRequest != 0)
        {
            g_abilityTargeting.DeliverTargetEvent(obj->CGameObject_data.Get(), &obj->position);
            EndTargeting();
        }
    }
    return true;
}

// FUNCTION: 0x00711A00
bool GameModeExplore::HandleMessage_PerformAbilityOnSelectedTargetMessage(void *message)
{
    CCObject *target = g_clientExoApp->GetObjectById(g_selectedTarget);
    int aim = g_abilityTargeting.GetAimTargetType();
    if (ValidTarget(target, aim))
    {
        int ability = g_abilityTargeting.ability;
        if (ability != 0)
        {
            float zero = 0.0f;
            Vector3f v;
            v.x = zero;
            v.y = zero;
            v.z = zero;
            UseAbility(ability, g_abilityTargeting.caster, g_abilityTargeting.item, target->CGameObject_data.Get(),
                       (int)&v);
            return true;
        }
        if (g_abilityTargeting.scriptRequest != 0)
        {
            g_abilityTargeting.DeliverTargetEvent(target->CGameObject_data.Get(), &target->position);
            EndTargeting();
        }
    }
    return true;
}

// FUNCTION: 0x00711AC0
bool GameModeExplore::HandleMessage_CancelAbilityTargetingMessage(void *message)
{
    g_clientExoApp->guiSystem->PlayGUISound(3, L"Click");
    EndTargeting();
    return true;
}

// FUNCTION: 0x00711B50
bool GameModeExplore::HandleMessage_PerformAbilityMessage(PerformAbilityMessage *message)
{
    CCCreature *creature;
    struct
    {
        int targetFlags;
        union {
            ECBase::ECString *itemTag;
            int key;
        };
        int abilityType;
        union {
            int modeOn;
            int useAttackTarget;
        };
    } locals;

    locals.targetFlags = 0;
    g_rules->GetInt(1, message->abilityId, 0xf642429, &locals.targetFlags);
    if (locals.targetFlags != 0)
    {
        g_aimRemake = true;
        locals.abilityType = 0;
        g_rules->GetInt(1, message->abilityId, 0xacefc4c2, &locals.abilityType);
        locals.modeOn = -1;
        creature = g_clientExoApp->GetCreatureById(message->creatureId);
        if (creature && creature->stats.Get())
        {
            CCCreatureStats *stats = creature->stats.Get();
            locals.modeOn = stats->IsModeOn(message->abilityId);
        }

        locals.itemTag = 0;
        CCObject *itemObject = g_clientExoApp->GetObjectById(message->itemId);
        if (itemObject)
        {
            locals.itemTag = &itemObject->tagText;
        }

        int usable = 1;
        if (creature)
        {
            CCCreatureStats *stats = creature->stats.Get();
            usable = stats->CanUseAbility(message->abilityId, 0, (std::wstring *)locals.itemTag);
        }
        if (!usable)
        {
            return true;
        }

        if (locals.targetFlags == 1)
        {
            Math::Vector4f v;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            UseAbility(message->abilityId, message->creatureId, message->itemId, message->creatureId, (int)&v);
        }
        else
        {
            locals.key = 0x2f;
            if (Input::Get()->IsDown(&locals.key) && (locals.targetFlags & 1))
            {
                Math::Vector4f v;
                v.x = 0.0f;
                v.y = 0.0f;
                v.z = 0.0f;
                UseAbility(message->abilityId, message->creatureId, message->itemId, message->creatureId, (int)&v);
            }
            else if (locals.abilityType == 2 && locals.modeOn == 1)
            {
                Math::Vector4f v;
                v.x = 0.0f;
                v.y = 0.0f;
                v.z = 0.0f;
                UseAbility(message->abilityId, message->creatureId, message->itemId, message->creatureId, (int)&v);
            }
            else
            {
                locals.useAttackTarget = 0;
                g_rules->GetInt(1, message->abilityId, 0x1c7ca631, &locals.useAttackTarget);
                bool beginTargeting = false;
                if (g_clientExoApp->GetObjectById(g_selectedTarget))
                {
                    if (ValidTarget(g_clientExoApp->GetObjectById(g_selectedTarget), locals.targetFlags))
                    {
                        Math::Vector4f v;
                        v.x = 0.0f;
                        v.y = 0.0f;
                        v.z = 0.0f;
                        UseAbility(message->abilityId, message->creatureId, message->itemId, g_selectedTarget, (int)&v);
                    }
                    else
                    {
                        BeginTargeting(message->abilityId, message->creatureId, message->itemId);
                    }
                }
                else if (locals.useAttackTarget)
                {
                    CCCreature *caster = g_clientExoApp->GetCreatureById(message->creatureId);
                    if (caster)
                    {
                        CClientExoApp *app = g_clientExoApp;
                        CCObject *target = app->GetObjectById(AttackTarget(caster));
                        if (target && ValidTarget(target, locals.targetFlags))
                        {
                            Math::Vector4f v;
                            v.x = 0.0f;
                            v.y = 0.0f;
                            v.z = 0.0f;
                            UseAbility(message->abilityId, message->creatureId, message->itemId,
                                       target->CGameObject_data.Get(), (int)&v);
                        }
                        else
                        {
                            beginTargeting = true;
                        }
                    }
                }
                else
                {
                    beginTargeting = true;
                }
                if (beginTargeting)
                {
                    BeginTargeting(message->abilityId, message->creatureId, message->itemId);
                }
            }
        }

        g_rules->GetInt(1, g_abilityTargeting.ability, 0x5d3e0787, &g_abilityTargeting.areaRow);
        if (g_abilityTargeting.areaRow > 0)
        {
            g_abilityTargeting.shape = 1;
            return true;
        }
        g_rules->GetInt(1, g_abilityTargeting.ability, 0x2eb7565c, &g_abilityTargeting.shape);
    }
    return true;
}

// FUNCTION: 0x00711E80
void GameModeExplore::CheckTargeting()
{
    if (g_abilityTargeting.attr.Get() == 0)
        return;
    if (g_abilityTargeting.ability == 0)
        return;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        if (id == g_abilityTargeting.caster)
            goto check;
    }
    EndTargeting();
check: {
    CCCreature *creature = g_clientExoApp->GetCreatureById(g_abilityTargeting.caster);
    if (creature != 0)
    {
        CCCreatureStats *stats = creature->stats.Get();
        if (stats->CanUseAbility(g_abilityTargeting.ability, 0, 0) != 0)
            return;
    }
}
    EndTargeting();
}

// From
// src/GameModes/0x00711F10_GameModeExplore_RegisterHandler_PerformAbilityMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformAbilityMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x00711F10;

template <> inline Handler_0x00711F10::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformAbilityMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformAbilityMessage);
}

// FUNCTION: 0x00711F10
void GameModeExplore::RegisterHandler_PerformAbilityMessage()
{
    Handler_0x00711F10 *h = new Handler_0x00711F10();
    if ((PerformAbilityMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityMessage::GetType::s_guard = PerformAbilityMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&PerformAbilityMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x00711FA0_GameModeExplore_RegisterHandler_PerformAbilityOnPlayerMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformAbilityOnPlayerMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x00711FA0;

template <> inline Handler_0x00711FA0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformAbilityOnPlayerMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformAbilityOnPlayerMessage);
}

// FUNCTION: 0x00711FA0
void GameModeExplore::RegisterHandler_PerformAbilityOnPlayerMessage()
{
    Handler_0x00711FA0 *h = new Handler_0x00711FA0();
    if ((PerformAbilityOnPlayerMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityOnPlayerMessage::GetType::s_guard = PerformAbilityOnPlayerMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityOnPlayerMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&PerformAbilityOnPlayerMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x00712030_GameModeExplore_RegisterHandler_PerformAbilityOnTargetUnderCursorMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformAbilityOnTargetUnderCursorMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x00712030;

template <> inline Handler_0x00712030::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformAbilityOnTargetUnderCursorMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformAbilityOnTargetUnderCursorMessage);
}

// FUNCTION: 0x00712030
void GameModeExplore::RegisterHandler_PerformAbilityOnTargetUnderCursorMessage()
{
    Handler_0x00712030 *h = new Handler_0x00712030();
    if ((PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard =
            PerformAbilityOnTargetUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityOnTargetUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(),
                   (unsigned int *)&PerformAbilityOnTargetUnderCursorMessage::s_classInfo, (unsigned int)h);
}

// From
// src/GameModes/0x007120C0_GameModeExplore_RegisterHandler_PerformAbilityOnSelectedTargetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformAbilityOnSelectedTargetMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x007120C0;

template <> inline Handler_0x007120C0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformAbilityOnSelectedTargetMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformAbilityOnSelectedTargetMessage);
}

// FUNCTION: 0x007120C0
void GameModeExplore::RegisterHandler_PerformAbilityOnSelectedTargetMessage()
{
    Handler_0x007120C0 *h = new Handler_0x007120C0();
    if ((PerformAbilityOnSelectedTargetMessage::GetType::s_guard & 1) == 0)
    {
        PerformAbilityOnSelectedTargetMessage::GetType::s_guard =
            PerformAbilityOnSelectedTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformAbilityOnSelectedTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(),
                   (unsigned int *)&PerformAbilityOnSelectedTargetMessage::s_classInfo, (unsigned int)h);
}

// From
// src/GameModes/0x00712150_GameModeExplore_RegisterHandler_CancelAbilityTargetingMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CancelAbilityTargetingMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x00712150;

template <> inline Handler_0x00712150::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const CancelAbilityTargetingMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CancelAbilityTargetingMessage);
}

// FUNCTION: 0x00712150
void GameModeExplore::RegisterHandler_CancelAbilityTargetingMessage()
{
    Handler_0x00712150 *h = new Handler_0x00712150();
    if ((CancelAbilityTargetingMessage::GetType::s_guard & 1) == 0)
    {
        CancelAbilityTargetingMessage::GetType::s_guard = CancelAbilityTargetingMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CancelAbilityTargetingMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&CancelAbilityTargetingMessage::s_classInfo,
                   (unsigned int)h);
}

// FUNCTION: 0x007121E0
void GameModeExplore::RebuildDragSelection(ECBase::ECDynArray<unsigned int> *list)
{
    int a, b;
    bool down = Input::Get()->IsDown(0x31);
    list->FUN_005198D0(false);
    DragPoint axis;
    Input::Get()->AxisPair(&axis.x, 0x2b);

    DragPoint minimum(MinInt(axis.x, s_dragSelectStart[0]), MinInt(axis.y, s_dragSelectStart[1]));
    DragPoint maximum(MaxInt(axis.x, s_dragSelectStart[0]), MaxInt(axis.y, s_dragSelectStart[1]));
    int width = maximum.x - minimum.x;
    int height = maximum.y - minimum.y;
    __declspec(align(16)) Rect rect;
    rect.x = minimum.x;
    rect.y = minimum.y;
    rect.h = height;
    rect.w = width;

    if (g_clientExoApp->GetParty() != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        ECBase::ECDynArray<unsigned int> *ids = &party->activePartyIds;
        Graphics::ICamera *__restrict camera = (Graphics::ICamera *)g_graphics->GetCurrentScene()->GetCamera();
        ECBase::ECDynArray<void *> sel(0);
        sel.ReserveIfAboveSize(9);
        unsigned int i = 0;
        if (0 < ids->size())
        {
            do
            {
                CCCreature *obj = g_clientExoApp->GetCreatureById((*ids)[i]);
                if (obj != 0)
                {
                    if (obj->ForScript_IsDead() == 0)
                    {
                        float pos[4];
                        pos[0] = obj->position.x;
                        pos[1] = obj->position.y;
                        a = 0;
                        pos[2] = obj->position.z;
                        b = 0;
                        pos[3] = 1.0f;
                        char hit;
                        camera->ProjectToScreenInt(pos, &a, &b, &hit);
                        int pt[2];
                        pt[0] = a;
                        pt[1] = b;
                        if ((hit && (char)rect.ContainsPointWithMargin(pt, 0, 0)) ||
                            (down && party->IsSelected((*ids)[i])))
                        {
                            list->push_back((*ids)[i]);
                        }
                    }
                }
                ++i;
            } while (i < ids->size());
        }
    }
}

// FUNCTION: 0x00712450
void GameModeExplore::UpdateDragSelect()
{
    GraphicsStructures::SelectionBox *box =
        (GraphicsStructures::SelectionBox *)g_clientExoApp->guiSystem->GetSelectionBox();
    if (!box)
        return;
    CameraControllerBase *cc = g_clientExoApp->gameModeController->cameraController;
    bool allow = ((bool(__thiscall *)(CameraControllerBase *))(*(void ***)cc)[16])(cc);
    if (!allow && modeNumber != 1)
    {
        box->visible = false;
        return;
    }
    bool down;
    {
        int key1 = 0x30;
        int key2;
        down = Input::Get()->IsDown(&key1) || (key2 = 0x31, Input::Get()->IsDown(&key2));
    }
    static DragPoint s_noDragStart(-1, -1);

    if (!s_dragSelecting && down)
    {
        if (s_dragSelectStart[0] == s_noDragStart.x && s_dragSelectStart[1] == s_noDragStart.y)
        {
            DragPoint temp;
            int key = 0x2b;
            int *v = Input::Get()->AxisPair(&temp.x, &key);
            s_dragSelectStart[0] = v[0];
            s_dragSelectStart[1] = v[1];
        }
        else
        {
            DragPoint temp;
            int key = 0x2b;
            int *v = Input::Get()->AxisPair(&temp.x, &key);
            if (abs(v[0] - s_dragSelectStart[0]) * 2 > 7)
                BeginDragSelect();
        }
    }
    else if (s_dragSelecting)
    {
        if (down)
        {
            SetDragSelectHighlight(&s_dragSelection, false);
            RebuildDragSelection(&s_dragSelection);
            SetDragSelectHighlight(&s_dragSelection, true);
        }
        else
        {
            SetDragSelectHighlight(&s_dragSelection, false);
            CCParty *party = g_clientExoApp->GetParty();
            if (party && s_dragSelection.InlineSize())
                party->SetSelection(&s_dragSelection, true);
            s_dragSelecting = false;
            *(DragPoint *)s_dragSelectStart = s_noDragStart;
            box->visible = false;
            return;
        }
    }
    else
    {
        SetDragSelectHighlight(&s_dragSelection, false);
        *(DragPoint *)s_dragSelectStart = s_noDragStart;
    }
    if (s_dragSelecting)
    {
        DragPoint p;
        box->visible = true;
        int key = 0x2b;
        Input::Get()->AxisPair(&p.x, &key);
        DragPoint tl(p.x < s_dragSelectStart[0] ? p.x : s_dragSelectStart[0],
                     p.y < s_dragSelectStart[1] ? p.y : s_dragSelectStart[1]);
        DragPoint br(p.x > s_dragSelectStart[0] ? p.x : s_dragSelectStart[0],
                     p.y > s_dragSelectStart[1] ? p.y : s_dragSelectStart[1]);
        if (!s_dragBoxMoved && (abs(tl.x - br.x) > 2 || abs(tl.y - br.y) > 2))
            s_dragBoxMoved = true;
        box->SetCorners(&tl.x, &br.x);
    }
    else
        box->visible = false;
}

// FUNCTION: 0x00712700
void GameModeExplore::UpdateSelectedTargetMarker()
{
    static int s_markedTargetId = -1;
    int id = -1;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        struct SelBox
        {
            int pad;
            ECBase::ECDynArray<CCCreature *> v;
            __forceinline SelBox() : v(0)
            {
            }
        };
        SelBox box;
        ECBase::ECDynArray<CCCreature *> &sel = box.v;
        party->GetSelectionFiltered(0x80, &sel);
        if (sel.InlineSize() != 0)
        {
            id = AttackTarget(SelAt(sel, 0));
            for (unsigned int i = 1; i < sel.InlineSize(); ++i)
            {
                if (id != AttackTarget(SelAt(sel, i)))
                    id = -1;
            }
        }
    }
    if (s_markedTargetId != id)
    {
        CCCreature *oldCreature = g_clientExoApp->GetCreatureById(s_markedTargetId);
        CCCreature *newCreature = g_clientExoApp->GetCreatureById(id);
        if (newCreature != 0)
            newCreature->SetCursorTargeted(true);
        if (oldCreature != 0)
            oldCreature->SetCursorTargeted(false);
        s_markedTargetId = id;
    }
}

extern ECBase::ECString g_partyPickerName;

extern ECBase::ECString g_emptyString;

// GameModeExplore and ClientScriptCommand both pass the controller's orders object in ECX.
// Orders.h declares the callees without that unused receiver.
typedef void(__thiscall *TalkOrder)(void *, unsigned int, unsigned int, const ECBase::ECString *);

typedef void(__thiscall *AttackOrder)(void *, unsigned int, unsigned int);

typedef void(__thiscall *UseObjectOrder)(void *, unsigned int, unsigned int, unsigned short);

static __forceinline unsigned int ObjectIdOf(CCObject *object)
{
    return object->CGameObject_data.Get();
}

// FUNCTION: 0x00712830
bool GameModeExplore::PerformActionOnTarget(void *objectPtr, int action, int extra)
{
    CCParty *party = g_clientExoApp->GetParty();
    if (!party)
        return false;
    GameModeController *controller = g_clientExoApp->gameModeController;
    void *orders = controller->field_0xAC;
    ECBase::ECDynArray<CCCreature *> selected(0);
    switch (action)
    {
    case 3: {
        CCObject *target = static_cast<CCObject *>(objectPtr);
        party->GetSelectionFiltered(0x80, &selected);
        if (!selected.RawFirst() || selected.InlineSize() == 0)
            return false;
        int id = ObjectIdOf(target);
        reinterpret_cast<TalkOrder>(&Orders::Talk)(orders, ObjectIdOf(selected[0]), id, &g_emptyString);
        if (EclipseGame::Get())
        {
            ECBase::ECString picker(g_partyPickerName);
            if (g_clientExoApp->GetModule())
                picker = g_clientExoApp->GetModule()->GetPartyPicker();
            GdaStore *store = g_rules->gdaStore;
            C2DASource *table = store->FindTableByName(&picker);
            CCParty *pool = g_clientExoApp->GetParty();
            CCCreature *creature = g_clientExoApp->GetCreatureById(id);
            if (table && pool && creature && pool->IsInPartyPool(id))
            {
                ECBase::ECString name(creature->tagText);
                int count = table->vf14();
                for (int i = 0; i < count; ++i)
                {
                    ECBase::ECString value;
                    if (table->GetStringByRowIndex(i, 0x88578372, &value) && name == value)
                    {
                        ECBase::ECString companion = value.CheckedSubstring(8, -1);
                        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'FCON', &companion, 0);
                        break;
                    }
                }
            }
        }
        CameraControllerExplore *camera = g_clientExoApp->gameModeController->cameraController;
        if (camera)
        {
            CCCreature *actor = selected[0];
            camera->vf28(ObjectIdOf(actor), reinterpret_cast<int>(&target->position));
            return true;
        }
        break;
    }
    case 4: {
        CCObject *target = static_cast<CCObject *>(objectPtr);
        party->GetSelectionFiltered(0x80, &selected);
        for (unsigned int i = 0; i < selected.InlineSize(); ++i)
        {
            int id = ObjectIdOf(target);
            reinterpret_cast<AttackOrder>(&Orders::Attack)(orders, ObjectIdOf(*selected.GetOrDefault(i)), id);
            CCCreature *creature = g_clientExoApp->GetCreatureById(ObjectIdOf(*selected.GetOrDefault(i)));
            if (creature)
            {
                CCCombatData *combat = creature->combatData;
                if (combat)
                    combat->attackTargetId = ObjectIdOf(target);
            }
        }
        return true;
    }
    case 8: {
        CCCreature *corpse = static_cast<CCObject *>(objectPtr)->GetCreature();
        if (corpse && corpse->IsDead() && corpse->bodyBagId != -1)
        {
            CCPlaceable *bodyBag = g_clientExoApp->GetPlaceableById(corpse->bodyBagId);
            if (bodyBag)
                objectPtr = bodyBag;
        }
        party->GetSelectionFiltered(0x80, &selected);
        CCObject *useTarget = static_cast<CCObject *>(objectPtr);
        if (selected.RawFirst() && selected.InlineSize() != 0 && useTarget->GetAction(extra))
        {
            int id = ObjectIdOf(useTarget);
            int creature = ObjectIdOf(selected[0]);
            reinterpret_cast<UseObjectOrder>(&Orders::UseObject)(orders, creature, id, useTarget->GetAction(extra));
            CameraControllerExplore *camera = g_clientExoApp->gameModeController->cameraController;
            if (camera)
            {
                CCCreature *actor = selected[0];
                camera->vf28(ObjectIdOf(actor), reinterpret_cast<int>(&useTarget->position));
                return true;
            }
        }
        return true;
    }
    case 5:
        if (g_clientExoApp->GetParty())
        {
            int id = ObjectIdOf(static_cast<CCObject *>(objectPtr));
            g_clientExoApp->GetParty()->Select(id, false);
        }
        return true;
    case 6:
        if (g_clientExoApp->GetParty())
        {
            int id = ObjectIdOf(static_cast<CCObject *>(objectPtr));
            g_clientExoApp->GetParty()->Deselect(id);
        }
        break;
    default:
        return false;
    }
    return true;
}

// FUNCTION: 0x00712DE0
bool GameModeExplore::HandleMessage_SelectHostileUnderCursorMessage(void *message)
{
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        ECBase::ECDynArray<CCCreature *> targets(0);
        party->GetSelectionFiltered(0x80, &targets);
        ObjectId cursor = cursorObject;
        for (unsigned int i = 0; i < targets.size(); ++i)
        {
            // This handler inlines the lookup. PerformActionOnTarget calls operator[] out of line.
            CCCreature *creature = SelAt(targets, i);
            int controlledId = (g_clientExoApp == 0) ? -1 : g_clientExoApp->GetControlledCreatureId();
            if (GetHostileTargetOfCreatureId(controlledId) != -1)
            {
                PerformPrimaryActionOnTargetUnderCursorMessage msg;
                Messages::Send(&msg, this);
            }
            if (creature != 0 && creature->combatData != 0)
            {
                creature->combatData->attackTargetId = cursor;
            }
        }
    }
    return true;
}

// From
// src/GameModes/0x00712F00_GameModeExplore_RegisterHandler_SelectHostileUnderCursorMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectHostileUnderCursorMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x00712F00;

template <> inline Handler_0x00712F00::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const SelectHostileUnderCursorMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SelectHostileUnderCursorMessage);
}

// FUNCTION: 0x00712F00
void GameModeExplore::RegisterHandler_SelectHostileUnderCursorMessage()
{
    Handler_0x00712F00 *h = new Handler_0x00712F00();
    if ((SelectHostileUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        SelectHostileUnderCursorMessage::GetType::s_guard = SelectHostileUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectHostileUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SelectHostileUnderCursorMessage::s_classInfo,
                   (unsigned int)h);
}

// FUNCTION: 0x00712F90
void GameModeExplore::Update(float dt)
{
    CheckTargeting();
    float zero = 0.0f;
    if (s_postCutsceneInputFilterTimer != zero)
    {
        s_postCutsceneInputFilterTimer = s_postCutsceneInputFilterTimer - dt;
        if (s_postCutsceneInputFilterTimer <= zero)
        {
            {
                PopInputMode(L"PostCutsceneInputFilter");
            }
            s_postCutsceneInputFilterTimer = zero;
        }
    }
    pickTimer = pickTimer - dt;
    if (pickTimer < zero || g_abilityTargeting.attr.Get() != 0)
    {
        pickTimer = 0.06666667f;
        UpdateCursor();
        UpdateHighlightedObject();
    }
    struct
    {
        int x, y;
    } axis;
    Input::Get()->AxisPair(&axis.x, 0x2b);
    if (axis.x == -1 && axis.y == -1)
        pickTimer = -1.0f;
    UpdatePartyFollowers();
    UpdateSelectedTargetMarker();
    if (AttackTargetById(g_clientExoApp->GetControlledCreatureId()) != -1)
        controlledAttackTarget = AttackTargetById(g_clientExoApp->GetControlledCreatureId());
    UpdateInteractionMarkers();
    if (Input::Get()->IsDown(0x3d) || Input::Get()->IsDown(0x46))
        g_clientExoApp->SetPaused(true, false);
    UpdateDragSelect();
    UpdateHoverObject();
    if (g_clientExoApp->worldClocksStopped == 0)
        UpdatePlayerSteering(dt);
    if (positionBlendFlag == 1 && !cameraRig->IsPositionBlending())
        positionBlendFlag = 0;
    if (g_clientExoApp->screenFade->colorFadeValue > zero)
    {
        if (!colorFadeActive)
        {
            colorFadeTimer = 0.0f;
            colorFadeActive = true;
            colorFadeStart = g_clientExoApp->screenFade->colorFadeValue;
        }
        float v = colorFadeTimer + dt;
        colorFadeTimer = v;
        if (v >= 2.0f)
        {
            v = (float)(colorFadeStart - (v - 2.0) * 0.5);
            if (v < 0.0f)
            {
                v = 0.0f;
                colorFadeActive = false;
            }
            g_clientExoApp->screenFade->SetColorFade(v);
        }
    }
    CCCreature *c = GetControlledCreature();
    if (c)
        c->UpdateAbilityEffectStatus();
    CCParty *p = g_clientExoApp->GetParty();
    if (p)
    {
        p->UpdateMemberGuiStats();
        p->UpdateHostileIndicators(dt);
    }
    UpdateAim();
    GameMode::ProcessGUIRequest();
    GameMode::Update(dt);
}

// FUNCTION: 0x007132B0
bool GameModeExplore::HandleMessage_PerformPrimaryActionOnTargetUnderCursorMessage(void *message)
{
    void *target = g_clientExoApp->GetObjectById(cursorObject);
    if (target != 0)
    {
        int kind = GetPrimaryActionKind(target);
        bool r = PerformActionOnTarget(target, kind, 0);
        return r == 1;
    }
    return false;
}

// FUNCTION: 0x00713300
bool GameModeExplore::HandleMessage_PerformSecondaryActionOnTargetUnderCursorMessage(void *message)
{
    void *object = g_clientExoApp->GetObjectById(cursorObject);
    if (object != 0)
    {
        int kind = GameModeExplore::GetSecondaryActionKind(object);
        bool r = PerformActionOnTarget(object, kind, 1);
        return r == 1;
    }
    return false;
}

// FUNCTION: 0x00713350
bool GameModeExplore::HandleMessage_PerformDefaultActionOnTargetMessage(void *message)
{
    void *target = g_clientExoApp->GetObjectById(g_selectedTarget);
    if (target != 0)
    {
        int kind = GetPrimaryActionKind(target);
        return PerformActionOnTarget(target, kind, 0);
    }
    return true;
}

// FUNCTION: 0x00713390
bool GameModeExplore::HandleMessage_PerformSecondaryActionOnTargetMessage(void *message)
{
    void *object = g_clientExoApp->GetObjectById(g_selectedTarget);
    if (object != 0)
    {
        int kind = GameModeExplore::GetSecondaryActionKind(object);
        PerformActionOnTarget(object, kind, 1);
    }
    return true;
}

// From
// src/GameModes/0x00713490_GameModeExplore_RegisterHandler_PerformPrimaryActionOnTargetUnderCursorMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformPrimaryActionOnTargetUnderCursorMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x00713490;

template <> inline Handler_0x00713490::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformPrimaryActionOnTargetUnderCursorMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformPrimaryActionOnTargetUnderCursorMessage);
}

// FUNCTION: 0x00713490
void GameModeExplore::RegisterHandler_PerformPrimaryActionOnTargetUnderCursorMessage()
{
    Handler_0x00713490 *h = new Handler_0x00713490();
    if ((PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard =
            PerformPrimaryActionOnTargetUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformPrimaryActionOnTargetUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(),
                   (unsigned int *)&PerformPrimaryActionOnTargetUnderCursorMessage::s_classInfo, (unsigned int)h);
}

// From
// src/GameModes/0x00713520_GameModeExplore_RegisterHandler_PerformSecondaryActionOnTargetUnderCursorMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<
    GameModeExplore, PerformSecondaryActionOnTargetUnderCursorMessage, &GameModeExplore::HandleMessage>
    Handler_0x00713520;

template <> inline Handler_0x00713520::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformSecondaryActionOnTargetUnderCursorMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformSecondaryActionOnTargetUnderCursorMessage);
}

// FUNCTION: 0x00713520
void GameModeExplore::RegisterHandler_PerformSecondaryActionOnTargetUnderCursorMessage()
{
    Handler_0x00713520 *h = new Handler_0x00713520();
    if ((PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard & 1) == 0)
    {
        PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard =
            PerformSecondaryActionOnTargetUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformSecondaryActionOnTargetUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(),
                   (unsigned int *)&PerformSecondaryActionOnTargetUnderCursorMessage::s_classInfo, (unsigned int)h);
}

// From
// src/GameModes/0x007135B0_GameModeExplore_RegisterHandler_PerformDefaultActionOnTargetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformDefaultActionOnTargetMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x007135B0;

template <> inline Handler_0x007135B0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformDefaultActionOnTargetMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformDefaultActionOnTargetMessage);
}

// FUNCTION: 0x007135B0
void GameModeExplore::RegisterHandler_PerformDefaultActionOnTargetMessage()
{
    Handler_0x007135B0 *h = new Handler_0x007135B0();
    if ((PerformDefaultActionOnTargetMessage::GetType::s_guard & 1) == 0)
    {
        PerformDefaultActionOnTargetMessage::GetType::s_guard =
            PerformDefaultActionOnTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformDefaultActionOnTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&PerformDefaultActionOnTargetMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x00713640_GameModeExplore_RegisterHandler_PerformSecondaryActionOnTargetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, PerformSecondaryActionOnTargetMessage,
                                                        &GameModeExplore::HandleMessage>
    Handler_0x00713640;

template <> inline Handler_0x00713640::MemberFunctionMessageHandler()
{
    typedef bool (GameModeExplore::*Callback)(const PerformSecondaryActionOnTargetMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_PerformSecondaryActionOnTargetMessage);
}

// FUNCTION: 0x00713640
void GameModeExplore::RegisterHandler_PerformSecondaryActionOnTargetMessage()
{
    Handler_0x00713640 *h = new Handler_0x00713640();
    if ((PerformSecondaryActionOnTargetMessage::GetType::s_guard & 1) == 0)
    {
        PerformSecondaryActionOnTargetMessage::GetType::s_guard =
            PerformSecondaryActionOnTargetMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PerformSecondaryActionOnTargetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(),
                   (unsigned int *)&PerformSecondaryActionOnTargetMessage::s_classInfo, (unsigned int)h);
}

// FUNCTION: 0x007136D0
void GameModeExplore::RegisterMessageHandlers()
{
    GameModeExplore *self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_FocusCameraOnObject();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_SelectNextCharacterMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousCharacterMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_PerformPrimaryActionOnTargetUnderCursorMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_PerformSecondaryActionOnTargetUnderCursorMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_PerformAbilityMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_PerformAbilityOnPlayerMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_PerformAbilityOnTargetUnderCursorMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_PerformAbilityOnSelectedTargetMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_PerformUseObjectMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_CancelAbilityTargetingMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_PerformDefaultActionOnTargetMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_PerformSecondaryActionOnTargetMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_SelectNextHostileTargetMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousHostileTargetMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_SelectNextUsableObjectMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousUsableObjectMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_SelectNextCreatureTargetMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousCreatureTargetMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_ShowAllFloatiesMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_HideAllFloatiesMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_CameraZoomInMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_CameraZoomOutMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_PreMoveCharacterToLocationMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_MoveCharacterToLocationMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_ToggleRunWalkMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_ToggleTacticalCameraMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_TeleportPlayerMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_SelectPartyMemberIndexMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_ToggleFullPartySelectMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_ToggleHoldPartyMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_SelectPartyMemberUnderCursorMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_SelectHostileUnderCursorMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_ShowPartyPickerMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_CenterOnMainPartyMemberMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_CenterOnObjectUnderCursorMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_CenterOnObjectMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_SetQuickslotMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_ActivateLinearTargetModeMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_ActivateAnalogTargetModeMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_EnableObjectGlowMessage();
    self = (GameModeExplore *)MessageRegistry::Get();
    self->RegisterHandler_DisableObjectGlowMessage();
}

// FUNCTION: 0x007138D0
int GameModeExplore::RegisterClass()
{
    StaticClassInfo();
    if (s_classInfo.id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        GameModeExplore::RegisterMessageHandlers();
    }
} // HACK(0x007138D0): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

// FUNCTION: 0x00713920
GameModeExplore::GameModeExplore(int a, void *b)
    : GameMode(a, b), cursorObject(-1), cursorHit(0), groundWalkable(false), hitCount(0), pickTimer(0),
      lastPickedObject(-1), unk6EC(-1), highlightedObject(-1)
{
    unkB4 = 99999.0f;
    unkB8 = 0;
    RegisterTokenObject(L"GameModeExplore", this);
    SmartData::IAttribute *selfAttr = static_cast<SmartData::IAttribute *>(this);
    RegisterNamedMember(selfAttr, L"GUITargetedPlayer", &s_guiTargetedPlayer);
    RegisterNamedMember(selfAttr, L"InTargetingMode", &g_abilityTargeting);
    RegisterNamedMember(selfAttr, L"TargetRadius", &s_targetRadius);
    RegisterNamedMember(selfAttr, L"CrossHairPosX", &s_crossHairPosX);
    RegisterNamedMember(selfAttr, L"CrossHairPosY", &s_crossHairPosY);
    RegisterNamedMember(selfAttr, L"PendingTargetID", &s_pendingTargetId);
    RegisterNamedMember(selfAttr, L"CameraPositionX", &s_cameraPositionX);
    RegisterNamedMember(selfAttr, L"CameraPositionY", &s_cameraPositionY);
    RegisterNamedMember(selfAttr, L"CameraOrientationY", &s_cameraOrientationY);
    RegisterNamedMember(selfAttr, L"CameraPivotPositionX", &s_cameraPivotPositionX);
    RegisterNamedMember(selfAttr, L"CameraPivotPositionY", &s_cameraPivotPositionY);
    disablesSaving = 0;
    enablesSaving = 1;
    modeNumber = 0;
    RegisterMessageText<SetQuickslotMessage>(L"SetQuickslotMessage");
}

CursorTarget GameModeExplore::g_abilityTargeting;

SmartData::Attribute<int> GameModeExplore::s_guiTargetedPlayer(0);

SmartData::Attribute<float> GameModeExplore::s_targetRadius(40.0f);

ECBase::ECDynArray<unsigned int> GameModeExplore::s_dragSelection(0);

SmartData::Attribute<int> GameModeExplore::s_crossHairPosX(-90);

SmartData::Attribute<int> GameModeExplore::s_crossHairPosY(-90);

SmartData::Attribute<int> GameModeExplore::s_pendingTargetId(-1);

SmartData::Attribute<float> GameModeExplore::s_cameraPositionX(0.0f);

SmartData::Attribute<float> GameModeExplore::s_cameraPositionY(0.0f);

SmartData::Attribute<float> GameModeExplore::s_cameraOrientationY(0.0f);

SmartData::Attribute<float> GameModeExplore::s_cameraPivotPositionX(0.0f);

SmartData::Attribute<float> GameModeExplore::s_cameraPivotPositionY(0.0f);

int GameModeExplore::g_aimRing = -1;

float GameModeExplore::s_postCutsceneInputFilterTimer;

bool GameModeExplore::g_aimRemake;

bool GameModeExplore::s_dragSelecting;

bool GameModeExplore::s_dragBoxMoved;

bool GameModeExplore::s_movePressed;

bool GameModeExplore::s_steeringReset;

int GameModeExplore::vf7C(int)
{
    return 1;
}

bool GameModeExplore::HandleMessage_ToggleTacticalCameraMessage(void *)
{
    return true;
}

int GameModeExplore::s_dragSelectStart[2];

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
