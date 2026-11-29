// The token text slot uses a four-byte VC8 member-function pointer.
namespace SmartData
{
class __single_inheritance IAttribute;
}

#include "ClientScriptCommand.h"
#include <string>
#include <vector>
#include "CVirtualMachine.h"
#include <windows.h>
extern "C" unsigned long __stdcall GetTickCount();
#include "ECBase/ECString.h"
#include "Animation/AnimationManager.h"
#include <stdlib.h>
#include <math.h>
#include "EclipseGame.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCObject.h"
#include "GameMode.h"
#include "CRules.h"
#include "C2DASource.h"
#include "Equipment.h"
#include "SmartData/Attribute.h"
#include "CCPlaceable.h"
#include "CCParty.h"
#include "CGameObject.h"
#include <xmmintrin.h>
#include "CProjectileManager.h"
#include "CProjectile.h"
#include "CCItem.h"
#include "CClientVirtualMachineCommands.h"
#include "CCCreatureStats.h"
#include "ECBase/ECDynArray.h"
#include "GameModeController.h"
#include "GdaStore.h"
#include "CResRef.h"
#include "ResRef.h"
#include "CCArea.h"
#include "CCCombatData.h"
#include "CAppearance.h"
#include "Stub.h"
#include "ItemLocation.h"
#include "ItemMove.h"
#include "Inventory.h"
#include "ScriptArray.h"
#include "CCAreaOfEffectObject.h"
#include "AIMaster.h"
#include "CSCommandHandler.h"
#include "Command.h"
#include "CommandPool.h"
#include "CGameEffect.h"
#include "CDataArrays.h"
#include "CGameObjectArray.h"
#include "EquipSlotKey.h"
#include "CreatureProperties.h"
#include "CreatureProperty.h"
#include "Orders.h"
#include "PlayerSteering.h"
#include "ScriptStackValue.h"
#include "CVirtualMachineScript.h"
#include "ScriptVariableTable.h"
#include "ScriptVariableKey.h"
#include "ItemIteratorHandle.h"
#include "ItemIteratorImpl.h"
#include "EffectsHolder.h"
#include "CScriptLocation.h"
#include <new>
#include "VC8StringOperations.h"
#include "GUI/PrintToLogWindowMessage.h"
#include "Console/Console.h"
#include "SmartData/TokenManager.h"
#include "PartyTactics.h"
#include "PartyTacticEntry.h"
#include "OnlineFeatures.h"
#include "IGUISystem.h"
#include "CCPlayer.h"
#include "CRoom.h"
#include "GameModeDialog.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Money.h"
#include "MessageRegistry.h"
#include "Game/ScriptConstants.h"
#include "Scripting/VMOpcodes.h"

namespace ScriptType = Scripting::ScriptType;
namespace VMError = Scripting::VMError;

namespace
{
// Handler IDs from the CClientVirtualMachineCommands dispatch table.
enum ClientCommandId
{
    kGetPosition = 0x0e,
    kGetEffects = 0x49,
    kHasEffects = 0x4a,
    kStringUpperCase = 0x55,
    kStringLowerCase = 0x56,
    kGetLocalInt = 0x59,
    kSetLocalInt = 0x5a,
    kGetLocalFloat = 0x5b,
    kSetLocalFloat = 0x5c,
    kGetObjectActive = 0x5e,
    kGetM2DAString = 0x63,
    kGetM2DAResource = 0x64,
    kGetM2DAInt = 0x65,
    kGetM2DAFloat = 0x66,
    kSetOrientation = 0x6b,
    kGetOrientation = 0x6c,
    kSetPosition = 0x6d,
    kGetAttackTarget = 0x70,
    kGetWeaponStyle = 0x76,
    kSetStealthEnabled = 0x77,
    kGetStealthEnabled = 0x7f,
    kGetArea = 0x86,
    kGetNearestObjectByTag = 0x95,
    kGetNearestObject = 0x96,
    kGetNearestObjectByGroup = 0x97,
    kGetNearestObjectByHostility = 0x98,
    kGetNearestObjectToLocation = 0x99,
    kFireProjectileToPosition = 0x9c,
    kFireProjectileAtObject = 0x9d,
    kGetObjectsInArea = 0xa2,
    kGetObjectInteractive = 0xa4,
};
} // namespace

extern CRules *g_rules;
extern CClientExoApp *g_clientExoApp;
extern CVirtualMachine *g_VirtualMachine;
extern wchar_t DAT_00adee0c[];
extern bool DAT_00B59409;
extern unsigned char DAT_00B593FC;
extern unsigned char DAT_00B59400;
extern float g_lineOfSightEyeHeight;

CCCreature *GetControlledCreature();

template <class T> T ECBase::ECDynArray<T>::s_default;
template <> bool ECBase::ECDynArray<unsigned int>::VectorContains(const unsigned int &value);
template <> void *ECBase::ECDynArray<unsigned int>::At(unsigned int index);
template <> void std::vector<unsigned int>::resize(size_type size);
template <> void std::vector<unsigned int>::push_back(const unsigned int &value);
template <> std::vector<void *>::size_type std::vector<void *>::size() const;

static __forceinline CreatureProperty *const *PropPtrAt(CreatureProperties &props, unsigned int id)
{
    static CreatureProperty *const nullProp = 0;
    if (id < props.InlineSize())
        return &props.CheckedAt(id);
    return &nullProp;
}

static __forceinline float LookupCreaturePropCurrent(CreatureProperties &props, unsigned int id)
{
    if (*PropPtrAt(props, id) != 0)
        return (*props.GetProperty(id))->GetCurrent();
    return 0.0f;
}

static __forceinline float LookupCreaturePropTotal(CreatureProperties &props, unsigned int id)
{
    if (*PropPtrAt(props, id) != 0)
        return (*props.GetProperty(id))->GetTotal();
    return 0.0f;
}

static __forceinline ResRef CopyResRef(const void *p)
{
    return *reinterpret_cast<const ResRef *>(p);
}

// Slot 12 constructs a string in the caller's hidden return buffer.
typedef ECBase::ECString (SmartData::IAttribute::*GetTokenTextMethod)();

#pragma inline_depth(0)

// FUNCTION: 0x006D2830
int ClientScriptCommand::CONSOLECOMMAND(int commandId, int parameterCount)
{
    ECBase::ECString popped;
    ECBase::ECString result;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return VMError::StackUnderflow;
    Console::Console *console = static_cast<Console::Console *>(Console::Console::Get());
    result = console->ExecuteCommand(popped, false);
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D2950
int ClientScriptCommand::UNEQUIPITEM(int commandId, int parameterCount)
{
    void *obj;
    int r = g_VirtualMachine->StackPopObject((int *)&obj);
    return r != 0 ? 0 : VMError::StackUnderflow;
}

// FUNCTION: 0x006D2980
int ClientScriptCommand::STRINGTOINT(int id, int nArgs)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    int v = ((ECBase::ECString *)&s)->WideToLongSigned();
    if (g_VirtualMachine->StackPushInteger(v) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D2A40
int ClientScriptCommand::SETWAITTIMEOUT(int id, int nArgs)
{
    float seconds;
    if (g_VirtualMachine->StackPopFloat(&seconds) == 0)
        return VMError::StackUnderflow;
    int ms = (int)((double)seconds * 1000.0);
    this->vf3C(ms);
    return 0;
}

// FUNCTION: 0x006D2A90
int ClientScriptCommand::GETANIMATIONLENGTH(int id, int nArgs)
{
    ECBase::ECString name;
    if (g_VirtualMachine->StackPopString(&name) == 0)
    {
        return VMError::StackUnderflow;
    }
    Animation::AnimationManager *mgr = Animation::AnimationManager::Get();
    float length = mgr->GetAnimationLength(name);
    if (g_VirtualMachine->StackPushFloat(length) == 0)
    {
        return VMError::StackOverflow;
    }
    return 0;
}

// FUNCTION: 0x006D2B70
int ClientScriptCommand::GETANIMATIONEVENTTIME(int id, int nArgs)
{
    ECBase::ECString name;
    int frame = 0;
    if (g_VirtualMachine->StackPopString(&name) == 0)
    {
        return VMError::StackUnderflow;
    }
    if (g_VirtualMachine->StackPopInteger(&frame) == 0)
    {
        return VMError::StackUnderflow;
    }
    Animation::AnimationManager *mgr = Animation::AnimationManager::Get();
    float t = mgr->GetEventTime(name, frame);
    if (g_VirtualMachine->StackPushFloat(t) == 0)
    {
        return VMError::StackOverflow;
    }
    return 0;
}

// FUNCTION: 0x006D2C60
int ClientScriptCommand::INTTOSTRING(int id, int nArgs)
{
    long value;
    if (g_VirtualMachine->StackPopInteger((int *)&value) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString s(value, 0);
    if (g_VirtualMachine->StackPushString(&s) == 0)
    {
        return VMError::StackOverflow;
    }
    return 0;
}

// FUNCTION: 0x006D2D20
int ClientScriptCommand::PRINTTOCONSOLE(int id, int nArgs)
{
    ECBase::ECString text;
    ECBase::ECString other;
    if (g_VirtualMachine->StackPopString(&text) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// FUNCTION: 0x006D2DE0
int ClientScriptCommand::PROBE(int id, int nArgs)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    float f;
    if (g_VirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// FUNCTION: 0x006D2E90
int ClientScriptCommand::INTTOFLOAT(int commandId, int argumentCount)
{
    int v;
    int r = g_VirtualMachine->StackPopInteger(&v);
    if (r == 0)
        return VMError::StackUnderflow;
    float f = (float)v;
    r = g_VirtualMachine->StackPushFloat(f);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D2EE0
int ClientScriptCommand::FLOATTOINT(int commandId, int argumentCount)
{
    float f;
    int r = g_VirtualMachine->StackPopFloat(&f);
    if (r == 0)
        return VMError::StackUnderflow;
    int v = (int)f;
    r = g_VirtualMachine->StackPushInteger(v);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D2F30
int ClientScriptCommand::SUBSTRING(int id, int nArgs)
{
    ECBase::ECString source;
    ECBase::ECString result;
    if (g_VirtualMachine->StackPopString(&source) == 0)
        return VMError::StackUnderflow;
    int start;
    if (g_VirtualMachine->StackPopInteger(&start) == 0)
        return VMError::StackUnderflow;
    int length;
    if (g_VirtualMachine->StackPopInteger(&length) == 0)
        return VMError::StackUnderflow;
    result = source.CheckedSubstring(start, length);
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D3090
int ClientScriptCommand::GETWAITUNTILRESULT(int id, int nArgs)
{
    ECBase::ECString s;
    int r = g_VirtualMachine->StackPushInteger(waitUntilDone != 1);
    if (r == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D3130
int ClientScriptCommand::RANDOM(int id, int nArgs)
{
    int range;
    int result = 0;
    if (g_VirtualMachine->StackPopInteger(&range) == 0)
        return VMError::StackUnderflow;
    if (range != 0)
    {
        result = rand() % range;
        if (range < 0)
            result = -result;
    }
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D3190
int ClientScriptCommand::OBJECTTOSTRING(int id, int nArgs)
{
    ECBase::ECString s;
    void *obj;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"%x", obj);
    if (g_VirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D3270
int ClientScriptCommand::FINDSUBSTRING(int id, int nArgs)
{
    ECBase::ECString haystack;
    ECBase::ECString needle;
    int pos;
    if (g_VirtualMachine->StackPopString(&haystack) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&needle) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&pos) == 0)
        return VMError::StackUnderflow;
    int found = haystack.find(needle, pos);
    if (g_VirtualMachine->StackPushInteger(found) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D33A0
int ClientScriptCommand::STRINGUPPERCASE(int id, int nArgs)
{
    ECBase::ECString src;
    ECBase::ECString dst;
    if (g_VirtualMachine->StackPopString(&src) == 0)
        return VMError::StackUnderflow;
    if (id == kStringUpperCase)
        ((ECBase::ECString *)&src)->ToUpperAscii(dst);
    else if (id == kStringLowerCase)
        ((ECBase::ECString *)&src)->ToLowerAscii(dst);
    if (g_VirtualMachine->StackPushString(&dst) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D34C0
int ClientScriptCommand::SENDTPMMESSAGE(int id, int nArgs)
{
    ECBase::ECString text;
    if (g_VirtualMachine->StackPopString(&text) == 0)
        return VMError::StackUnderflow;
    return 0;
}

// FUNCTION: 0x006D3550
int ClientScriptCommand::STRINGTOFLOAT(int id, int nArgs)
{
    ECBase::ECString s;
    if (!g_VirtualMachine->StackPopString(&s))
        return VMError::StackUnderflow;
    float f = ((ECBase::ECString *)&s)->WideToFloat();
    if (g_VirtualMachine->StackPushFloat(f) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D3620
int ClientScriptCommand::COS(int commandId, int argumentCount)
{
    float v;
    int r = g_VirtualMachine->StackPopFloat(&v);
    if (r == 0)
        return VMError::StackUnderflow;
    float c = (float)cos((double)v);
    r = g_VirtualMachine->StackPushFloat(c);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D3680
int ClientScriptCommand::SIN(int commandId, int argumentCount)
{
    float buf[2];
    int r = g_VirtualMachine->StackPopFloat(&buf[0]);
    if (r == 0)
        return VMError::StackUnderflow;
    buf[1] = (float)sin((double)buf[0]);
    r = g_VirtualMachine->StackPushFloat(buf[1]);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D36E0
int ClientScriptCommand::TAN(int commandId, int nArgs)
{
    float v;
    if (g_VirtualMachine->StackPopFloat(&v) == 0)
        return VMError::StackUnderflow;
    float r = (float)tan((double)v);
    return g_VirtualMachine->StackPushFloat(r) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D3740
int ClientScriptCommand::ACOS(int commandId, int argumentCount)
{
    float res;
    float v;
    int r = g_VirtualMachine->StackPopFloat(&v);
    if (r == 0)
        return VMError::StackUnderflow;
    res = (float)acos((double)v);
    r = g_VirtualMachine->StackPushFloat(res);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D37A0
int ClientScriptCommand::ASIN(int commandId, int nArgs)
{
    float a;
    float b;
    int r = g_VirtualMachine->StackPopFloat(&a);
    if (r == 0)
        return VMError::StackUnderflow;
    b = (float)(a * 0.017453279346227646);
    b = (float)asin((double)b);
    r = g_VirtualMachine->StackPushFloat(b);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D3810
int ClientScriptCommand::ATAN(int commandId, int nArgs)
{
    float a;
    float b;
    int r = g_VirtualMachine->StackPopFloat(&a);
    if (r == 0)
        return VMError::StackUnderflow;
    b = (float)(a * 0.017453279346227646);
    b = (float)atan((double)b);
    r = g_VirtualMachine->StackPushFloat(b);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D3880
int ClientScriptCommand::GETHASACHIEVEMENTBYID(int id, int nArgs)
{
    unsigned char value = 0;
    ECBase::ECString s;
    int arg;
    if (g_VirtualMachine->StackPopInteger(&arg) == 0)
        return VMError::StackUnderflow;
    if (EclipseGame::Get() != 0)
    {
        if (EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByIndex(arg) != 0)
            value = 1;
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D3C30
int ClientScriptCommand::SHUTDOWN(int id, int nArgs)
{
    if (g_clientExoApp->GetModule() != 0)
    {
        CCModule *module = g_clientExoApp->GetModule();
        if (module->CurrentArea() != 0)
        {
            g_clientExoApp->ReturnToStartMenu(0);
        }
    }
    return 0;
}

#pragma inline_depth()

// FUNCTION: 0x006D3C70
int ClientScriptCommand::PERFORMWALKTO(int id, int nArgs)
{
    Math::Vector4f pos;
    float zero = 0.0f;
    pos.x = zero;
    pos.y = zero;
    pos.z = zero;
    if (g_VirtualMachine->StackPopVector((float *)&pos) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->GetParty() != 0)
    {
        int cid;
        if (g_clientExoApp == 0)
            cid = -1;
        else
            cid = g_clientExoApp->GetControlledCreatureId();
        CCCreature *creature = g_clientExoApp->GetCreatureById(cid);
        if (creature != 0)
        {
            PlayerSteering *steer = creature->playerSteering;
            if (steer != 0)
                steer->MoveToPoint(&pos, -1);
        }
    }
    return 0;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D3D00
int ClientScriptCommand::VECTOR(int id, int nArgs)
{
    __declspec(align(16)) Vector3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_VirtualMachine->StackPopFloat(&v.x) != 0)
    {
        if (g_VirtualMachine->StackPopFloat(&v.y) != 0)
        {
            if (g_VirtualMachine->StackPopFloat(&v.z) != 0)
                return g_VirtualMachine->StackPushVector((float *)&v) != 0 ? 0 : VMError::StackOverflow;
        }
    }
    return VMError::StackUnderflow;
}

// FUNCTION: 0x006D3D80
int ClientScriptCommand::EQUIPITEM(int id, int nArgs)
{
    int creatureId;
    int itemId;
    int slot;
    if (g_VirtualMachine->StackPopObject(&creatureId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopObject(&itemId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&slot) == 0)
        return VMError::StackUnderflow;
    CCCreature *creature = (CCCreature *)g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
    {
        CCItem *item = (CCItem *)g_clientExoApp->GetItemById(itemId);
        if (item != 0)
            creature->Equip(item, slot, static_cast<int>(ScriptConst::INVALID_WEAPON_SET));
    }
    return 0;
}

// FUNCTION: 0x006D3E10
int ClientScriptCommand::GETISOBJECTVALID(int id, int nArgs)
{
    void *obj;
    int found = 0;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->GetGameObjectById((int)obj) != 0)
        found = 1;
    int r = g_VirtualMachine->StackPushInteger(found);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D3E70
int ClientScriptCommand::GETOBJECTBYTAG(int id, int nArgs)
{
    int value = -1;
    ECBase::ECString name;
    int tag;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&tag) == 0)
        return VMError::StackUnderflow;
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
        value = module->ForScript_GetObjectByTag(&name, tag);
    if (g_VirtualMachine->StackPushObject(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

#pragma inline_depth()

// FUNCTION: 0x006D3F60
int ClientScriptCommand::GETDISTANCEBETWEENOBJECTS(int id, int nArgs)
{
    float dist = -1.0f;
    int id1;
    if (g_VirtualMachine->StackPopObject(&id1) == 0)
        return VMError::StackUnderflow;
    int id2;
    if (g_VirtualMachine->StackPopObject(&id2) == 0)
        return VMError::StackUnderflow;
    CCObject *o1 = g_clientExoApp->GetObjectById(id1);
    CCObject *o2 = g_clientExoApp->GetObjectById(id2);
    if (o1 != 0 && o2 != 0)
    {
        Math::Vector4f diff;
        diff.v = _mm_sub_ps(o1->position.v, o2->position.v);
        dist = Vector3::Magnitude(reinterpret_cast<const Vector3 &>(diff));
    }
    return g_VirtualMachine->StackPushFloat(dist) ? 0 : VMError::StackOverflow;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D4030
int ClientScriptCommand::GETCURRENTANIMATION(int commandId, int argumentCount)
{
    int anim = 0;
    int obj = -1;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        anim = o->GetPlayingAnimation();
    int r = g_VirtualMachine->StackPushInteger(anim);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D40A0
int ClientScriptCommand::SETANIMATION(int id, int nArgs)
{
    int objId = -1;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    unsigned short animArr[2];
    if (g_VirtualMachine->StackPopInteger((int *)animArr) == 0)
        return VMError::StackUnderflow;
    void *obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0)
    {
        typedef void(__thiscall * AnimFn)(void *, int, float, float, int);
        void **vt = *(void ***)obj;
        ((AnimFn)vt[0xb0 / 4])(obj, animArr[0], 1.0f, -2.0f, 1);
    }
    return 0;
}

// FUNCTION: 0x006D4120
int ClientScriptCommand::PLAYFIREANDFORGETANIMATION(int id, int nArgs)
{
    int obj = -1;
    int anim;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&anim) == 0)
        return VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        o->PlayOverlayAnimation((unsigned short)anim, 0, 5.0f);
    return 0;
}

#pragma inline_depth()

// FUNCTION: 0x006D41A0
int ClientScriptCommand::PERFORMUSEOBJECT(int id, int nArgs)
{
    int a;
    int b;
    if (g_VirtualMachine->StackPopObject(&a) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopObject(&b) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->gameModeController != 0)
    {
        CCObject *obj = g_clientExoApp->GetObjectById((unsigned int)b);
        if (obj != 0)
        {
            void *orders = g_clientExoApp->gameModeController->field_0xAC;
            typedef int(__thiscall * ResolveUseAction)(CCObject *, int);
            int action = (*reinterpret_cast<ResolveUseAction **>(obj))[64](obj, 0);
            typedef void(__thiscall * UseObjectOrder)(void *, int, int, int);
            reinterpret_cast<UseObjectOrder>(&Orders::UseObject)(orders, a, b, action);
        }
    }
    return 0;
}

// FUNCTION: 0x006D4230
int ClientScriptCommand::PRINTTOLOGWINDOW(int id, int nArgs)
{
    std::wstring text;
    if (g_VirtualMachine->StackPopString((ECBase::ECString *)&text) == 0)
        return VMError::StackUnderflow;
    std::wstring logType;
    if (nArgs >= 2)
    {
        if (g_VirtualMachine->StackPopString((ECBase::ECString *)&logType) == 0)
            return VMError::StackUnderflow;
    }
    Messages::Send(&GUI::PrintToLogWindowMessage(text, logType, true), g_clientExoApp->GetGUISystem());
    return 0;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D4380
int ClientScriptCommand::EXIT(int commandId, int argumentCount)
{
    int local_8 = 0;
    int local_4 = 0;
    if (g_VirtualMachine->StackPopInteger(&local_8) == 0)
        return VMError::StackUnderflow;
    if (argumentCount > 1 && g_VirtualMachine->StackPopInteger(&local_4) == 0)
        return VMError::StackUnderflow;
    g_VirtualMachine->balancedRun = 0;
    if (local_8 != 0)
    {
        g_clientExoApp->ReturnToStartMenu(0);
        return 0;
    }
    EclipseGame::Get()->RequestExit(local_4);
    EclipseGame::Get()->Shutdown();
    return 0;
}

#pragma inline_depth()

// FUNCTION: 0x006D4420
int ClientScriptCommand::PERFORMATTACK(int commandId, int argumentCount)
{
    void *target;
    if (g_VirtualMachine->StackPopObject((int *)&target) == 0)
        return VMError::StackUnderflow;
    GameModeController *gmc = g_clientExoApp->gameModeController;
    if (gmc != 0)
    {
        g_clientExoApp->GetParty();
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        typedef void(__thiscall * AttackOrder)(void *, int, void *);
        reinterpret_cast<AttackOrder>(&Orders::Attack)(gmc->field_0xAC, id, target);
    }
    return 0;
}

// FUNCTION: 0x006D4480
int ClientScriptCommand::PERFORMABILITY(int commandId, int argumentCount)
{
    Math::Vector4f vec;
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = 0.0f;
    int id = 0;
    void *arr = (void *)0xffffffff;
    void *ev = (void *)0xffffffff;
    if (g_VirtualMachine->StackPopObject((int *)&arr) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopObject((int *)&ev) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopVector(&vec.x) == 0)
        return VMError::StackUnderflow;
    GameModeController *gmc = g_clientExoApp->gameModeController;
    if (gmc != 0)
    {
        if (gmc->GetGameMode() != 0)
        {
            typedef void(__thiscall * UseAbilityOrder)(void *, unsigned int, unsigned int, unsigned int, void *,
                                                       Math::Vector4f *);
            reinterpret_cast<UseAbilityOrder>(&Orders::UseAbility)(g_clientExoApp->gameModeController->field_0xAC, id,
                                                                   reinterpret_cast<unsigned int>(arr), -1, ev, &vec);
        }
    }
    return 0;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D4560
int ClientScriptCommand::GETINTTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    int result = -1;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    SmartData::IAttribute *found = SmartData::TokenManager::Get()->Find(name, 0);
    if (found != 0)
    {
        result = (found->*(*reinterpret_cast<const GetTokenTextMethod *const *>(found))[12])().WideToLongSigned();
    }
    if (g_VirtualMachine->StackPushInteger(result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D4660
int ClientScriptCommand::GETFLOATTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    float value = -1.0f;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    SmartData::IAttribute *tok = SmartData::TokenManager::Get()->Find(name, 0);
    if (tok != 0)
    {
        value = (tok->*(*reinterpret_cast<const GetTokenTextMethod *const *>(tok))[12])().WideToFloat();
    }
    if (g_VirtualMachine->StackPushFloat(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

#pragma inline_depth()

// FUNCTION: 0x006D4770
int ClientScriptCommand::GETSTRINGTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString popped;
    ECBase::ECString result;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return VMError::StackUnderflow;
    SmartData::IAttribute *tok = SmartData::TokenManager::Get()->Find(popped, 0);
    if (tok != 0)
        result = (tok->*(*reinterpret_cast<const GetTokenTextMethod *const *>(tok))[12])();
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D48B0
int ClientScriptCommand::SETFLOATTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    float value;
    int flag = 0;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    SmartData::IAttribute *token = SmartData::TokenManager::Get()->Find(name, 0);
    if (token != 0)
    {
        ECBase::ECString text;
        ECBase::ECString::Format(&text, (unsigned short *)L"%f", (double)value);
        token->SetFromText(&text);
        flag = 1;
    }
    int pushed = g_VirtualMachine->StackPushInteger(flag);
    if (pushed == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D49F0
int ClientScriptCommand::SETINTTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    int ok = 0;
    int value;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&value) == 0)
        return VMError::StackUnderflow;
    SmartData::IAttribute *token = SmartData::TokenManager::Get()->Find(name, 0);
    if (token != 0)
    {
        ECBase::ECString text;
        ECBase::ECString::Format(&text, (unsigned short *)L"%d", value);
        token->SetFromText(&text);
        ok = 1;
    }
    if (g_VirtualMachine->StackPushInteger(ok) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D4B30
int ClientScriptCommand::SETSTRINGTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString name;
    ECBase::ECString value;
    int found = 0;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&value) == 0)
        return VMError::StackUnderflow;
    SmartData::IAttribute *obj = SmartData::TokenManager::Get()->Find(name, 0);
    if (obj != 0)
    {
        obj->SetFromText(&value);
        found = 1;
    }
    if (g_VirtualMachine->StackPushInteger(found) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D4C70
int ClientScriptCommand::SENDDIALOGREPLY(int commandId, int argumentCount)
{
    int reply;
    int result = 0;
    if (g_VirtualMachine->StackPopInteger(&reply) == 0)
        return VMError::StackUnderflow;
    GameMode *mode = g_clientExoApp->gameModeController->currentModeObject;
    if (mode->modeNumber == ScriptConst::GM_DIALOG)
    {
        result = static_cast<GameModeDialog *>(mode)->TakeReply(reply);
    }
    int r = g_VirtualMachine->StackPushInteger(result);
    return r != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D4CE0
int ClientScriptCommand::ISINDIALOG(int commandId, int argumentCount)
{
    int inDialog = 0;
    GameModeController *ctl = g_clientExoApp->gameModeController;
    if (ctl != 0)
    {
        GameMode *mode = ctl->currentModeObject;
        if (mode != 0 && mode->modeNumber == ScriptConst::GM_DIALOG)
            inDialog = 1;
    }
    int r = g_VirtualMachine->StackPushInteger(inDialog);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D4D20
int ClientScriptCommand::SETCOMBATSTATE(int commandId, int argumentCount)
{
    int obj;
    int state;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&state) == 0)
        return VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->SetCombatState(state == 1);
    return 0;
}

// FUNCTION: 0x006D4D90
int ClientScriptCommand::GETCOMBATSTATE(int commandId, int argumentCount)
{
    int value;
    int obj = -1;
    value = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        value = c->combatData->combatState;
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D4E00
int ClientScriptCommand::GETAREANAME(int commandId, int argumentCount)
{
    ECBase::ECString result;
    CCObject *obj = (CCObject *)g_clientExoApp->GetControlledCreature();
    if (obj != 0)
    {
        CCArea *area = obj->Area();
        if (area != 0)
        {
            ResRef ref;
            reinterpret_cast<CResRef &>(ref).CopyLowered(CResRef(reinterpret_cast<const CResRef &>(area->ref68)));
            char *text = ref.ToCString();
            result = text;
        }
        if (g_VirtualMachine->StackPushString(&result) == 0)
            return VMError::StackOverflow;
    }
    return 0;
}

// FUNCTION: 0x006D4F60
int ClientScriptCommand::VECTORTOSTRING(int commandId, int argumentCount)
{
    Math::Vector4f vec;
    vec.x = 0.0;
    vec.y = 0.0;
    vec.z = 0.0;
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopVector(&vec.x) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString::Format(&s, L"%f, %f, %f", vec.x, vec.y, vec.z);
    if (g_VirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

#pragma inline_depth()

// FUNCTION: 0x006D5060
int ClientScriptCommand::GETSTRINGLENGTH(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPushInteger(s.size()) == 0)
        return VMError::StackOverflow;
    return 0;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D5120
int ClientScriptCommand::GET2DARESOURCE(int commandId, int argumentCount)
{
    ECBase::ECString name;
    ECBase::ECString result;
    int tableId = -1;
    int rowId;
    if (!g_VirtualMachine->StackPopInteger(&tableId))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopString(&name))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopInteger(&rowId))
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(tableId);
    if (table)
    {
        unsigned int crc = ((ECBase::ECString *)&name)->Trim(DAT_00adee0c).ToLowerAscii().Crc32();
        table->GetStringByRowId(rowId, crc, &result);
    }
    if (!g_VirtualMachine->StackPushResource(&result))
        return VMError::StackOverflow;
    return 0;
}

#pragma inline_depth()

// FUNCTION: 0x006D52F0
int ClientScriptCommand::GET2DASTRING(int commandId, int argumentCount)
{
    ECBase::ECString popped;
    ECBase::ECString result;
    int tableId;
    int rowId;
    tableId = -1;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&rowId) == 0)
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(tableId);
    if (table != 0)
    {
        table->GetStringByRowId(rowId, popped.Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &result);
    }
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return VMError::StackOverflow;
    return 0;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D54C0
int ClientScriptCommand::GET2DAINT(int commandId, int argumentCount)
{
    ECBase::ECString popped;
    int value = 0;
    int id = -1;
    int row;
    if (g_VirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&row) == 0)
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(id);
    if (table != 0)
    {
        table->GetIntByRowId(
            row, ((ECBase::ECString *)&((ECBase::ECString *)&popped)->Trim(DAT_00adee0c))->ToLowerAscii().Crc32(),
            &value);
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D5650
int ClientScriptCommand::GET2DAFLOAT(int commandId, int argumentCount)
{
    ECBase::ECString popped;
    float value = 0.0f;
    int id = -1;
    int row;
    if (g_VirtualMachine->StackPopInteger(&id) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&row) == 0)
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(id);
    if (table != 0)
    {
        table->GetFloatByRowId(
            row, ((ECBase::ECString *)&((ECBase::ECString *)&popped)->Trim(DAT_00adee0c))->ToLowerAscii().Crc32(),
            &value);
    }
    if (g_VirtualMachine->StackPushFloat(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D57E0
int ClientScriptCommand::GET2DAROWS(int commandId, int argumentCount)
{
    int rows = 0;
    int tableId = -1;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = reinterpret_cast<C2DASource *>(store->FindTable(tableId));
    if (table != 0)
        rows = table->vf14();
    int r = g_VirtualMachine->StackPushInteger(rows);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D5850
int ClientScriptCommand::GET2DACOLUMNS(int commandId, int argumentCount)
{
    int columns = 0;
    int tableId = -1;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(tableId);
    if (table != 0)
        columns = table->GetColumnCount();
    int r = g_VirtualMachine->StackPushInteger(columns);
    return r != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth()

// FUNCTION: 0x006D58C0
int ClientScriptCommand::GETARRAYSIZE(int commandId, int argumentCount)
{
    int value = 0;
    ScriptStackValue local = (reinterpret_cast<Stub *>(&local)->ZeroDwords_0_4_8(), local);
    if (g_VirtualMachine->StackPopValue(&local) == 0)
        return VMError::StackUnderflow;
    if ((local.tag == ScriptType::IntArray || local.tag == ScriptType::FloatArray ||
         local.tag == ScriptType::StringArray || local.tag == ScriptType::ObjectArray ||
         local.tag == ScriptType::EngineStructureArray || local.tag == ScriptType::EngineStructureArray + 1 ||
         local.tag == ScriptType::EngineStructureArray + 2 || local.tag == ScriptType::EngineStructureArray + 3 ||
         local.tag == ScriptType::EngineStructureArray + 4 || local.tag == ScriptType::EngineStructureArray + 5 ||
         local.tag == ScriptType::EngineStructureArray + 6 || local.tag == ScriptType::EngineStructureArray + 7 ||
         local.tag == ScriptType::EngineStructureArray + 8 || local.tag == ScriptType::EngineStructureArray + 9) &&
        local.value != 0)
    {
        value = ((ScriptArray *)local.value)->Size();
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D59E0
int ClientScriptCommand::GETISVISIBLE(int commandId, int argumentCount)
{
    void *obj;
    int visible = 0;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    void *o = g_clientExoApp->GetObjectById((unsigned int)obj);
    if (o != 0)
        visible = *(unsigned char *)((char *)o + 0x23c);
    int r = g_VirtualMachine->StackPushInteger(visible);
    return r != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth()

// FUNCTION: 0x006D5A40
int ClientScriptCommand::SQRT(int commandId, int argumentCount)
{
    float value;
    if (g_VirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    float result;
    if (value > 0.0f)
        result = (float)sqrt(value);
    else
        result = 0.0f;
    return g_VirtualMachine->StackPushFloat(result) != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D5AB0
int ClientScriptCommand::GETROOMID(int commandId, int argumentCount)
{
    Math::Vector4f pos;
    int id;
    int value = -1;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        pos.v = obj->position.v;
        CCArea *area = g_clientExoApp->GetAreaById(id);
        if (area != 0)
            value = area->GetRoomIdAt(&pos);
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth()

// FUNCTION: 0x006D5B50
int ClientScriptCommand::GETROOMVISIBILITY(int commandId, int argumentCount)
{
    int roomId;
    int value = -1;
    if (g_VirtualMachine->StackPopInteger(&roomId) == 0)
        return VMError::StackUnderflow;
    unsigned int creatureId = g_clientExoApp->GetControlledCreatureId();
    CCArea *area = g_clientExoApp->GetAreaById(creatureId);
    if (area != 0)
    {
        CRoom *room = static_cast<CRoom *>(area->GetRoomById(roomId));
        if (room != 0)
            value = room->seenState;
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D5BD0
int ClientScriptCommand::GETOBJECTTAG(int commandId, int argumentCount)
{
    int obj;
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCObject *p = g_clientExoApp->GetObjectById(obj);
    if (p != 0)
    {
        s = p->tagText;
    }
    if (g_VirtualMachine->StackPushString(&s) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D5CB0
int ClientScriptCommand::GETTIME(int commandId, int argumentCount)
{
    DWORD t = 0;
    if (g_clientExoApp != 0 && g_clientExoApp->worldTimer != 0)
        t = GetTickCount();
    int r = g_VirtualMachine->StackPushInteger((int)t);
    return r != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth()

// FUNCTION: 0x006D5CF0
int ClientScriptCommand::GETISLEVELLOADED(int commandId, int argumentCount)
{
    int v = 0;
    if (g_clientExoApp != 0)
    {
        if (g_clientExoApp->GetModule() != 0)
        {
            v = g_clientExoApp->GetModule()->levelLoaded;
        }
    }
    int r = g_VirtualMachine->StackPushInteger(v);
    return r != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D5D40
int ClientScriptCommand::GETACTIVEWEAPONSET(int commandId, int argumentCount)
{
    int weaponSet = 0;
    if (g_clientExoApp->gameModeController != 0)
    {
        g_clientExoApp->GetParty();
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        CCCreature *c = (g_clientExoApp->GetCreatureById(id));
        if (c != 0)
        {
            Equipment *e = c->equipment.Get();
            weaponSet = e->GetActiveWeaponSet();
        }
    }
    int r = g_VirtualMachine->StackPushInteger(weaponSet);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D5DB0
int ClientScriptCommand::SWITCHWEAPONSET(int commandId, int argumentCount)
{
    int value;
    if (g_VirtualMachine->StackPopInteger(&value) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->gameModeController != 0)
    {
        g_clientExoApp->GetParty();
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        CCCreature *c = g_clientExoApp->GetCreatureById(id);
        if (c != 0)
            c->ForScript_SwitchWeaponSet(value);
    }
    return 0;
}

// FUNCTION: 0x006D5E20
int ClientScriptCommand::PERFORMLOOTOBJECT(int commandId, int argumentCount)
{
    int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->gameModeController != 0)
    {
        g_clientExoApp->GetParty();
        unsigned int id;
        if (g_clientExoApp == 0)
            id = 0xffffffff;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        CCCreature *cr = g_clientExoApp->GetCreatureById(id);
        CCPlaceable *pl = g_clientExoApp->GetPlaceableById(obj);
        if (cr != 0 && pl != 0)
        {
            ItemLocation::MoveAllItems(pl->inventory.Get(), cr->inventory.Get());
        }
    }
    return 0;
}

// FUNCTION: 0x006D5ED0
int ClientScriptCommand::GUIPRINTHIERARCHY(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
        gui->PrintMovieHierarchy(&s);
    return 0;
}

// FUNCTION: 0x006D5F90
int ClientScriptCommand::GUIFINDELEMENT(int commandId, int argumentCount)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_VirtualMachine->StackPopString(&a) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&b) == 0)
        return VMError::StackUnderflow;
    bool found = false;
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        found = gui->IsMovieOnStage(&a, &b);
    }
    if (g_VirtualMachine->StackPushInteger(found ? 1 : 0) == 0)
        return VMError::StackOverflow;
    return 0;
}

#pragma inline_depth()

// FUNCTION: 0x006D60D0
int ClientScriptCommand::GUICALLFUNCTION(int commandId, int argumentCount)
{
    ECBase::ECString a;
    ECBase::ECString b;
    ECBase::ECString c;
    if (g_VirtualMachine->StackPopString(&a) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&b) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&c) == 0)
        return VMError::StackUnderflow;
    IGUISystem *gs = g_clientExoApp->guiSystem;
    if (gs != 0)
        gs->CallFunctionOnMovie(&a, &b, &c);
    return 0;
}

// FUNCTION: 0x006D6210
int ClientScriptCommand::GETLOCALSTRING(int commandId, int argumentCount)
{
    // ScriptVariableKey_wstring initializes the key in place.
    struct
    {
        union {
            float fval;
            int keyStorage[sizeof(ScriptVariableKey) / sizeof(int)];
        };
        int objectId;
    } locals;
    ECBase::ECString name;
    int ival = 0;
    locals.fval = 0.0f;
    ECBase::ECString result("");
    if (!g_VirtualMachine->StackPopObject(&locals.objectId))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopString(&name))
        return VMError::StackUnderflow;
    ScriptVariableTable *backend = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(locals.objectId);
    if (obj != 0)
    {
        if (obj->objectType == 4)
        {
            CCArea *p = reinterpret_cast<CCArea *>(obj->AsArea());
            backend = &p->variableTable;
        }
        else if (obj->objectType == 3)
        {
            CCModule *p = reinterpret_cast<CCModule *>(obj->AsModule());
            backend = &p->variableTable;
        }
        else if (obj->AsObject() != 0)
        {
            CCObject *p = reinterpret_cast<CCObject *>(obj->AsObject());
            backend = &p->scriptVariables;
        }
    }
    if (commandId == kGetLocalInt)
    {
        if (backend != 0)
        {
            ScriptVariableKey &key = *(ScriptVariableKey *)locals.keyStorage;
            key.ScriptVariableKey_wstring(g_VirtualMachine->GetDword_0x0(), &name, 1);
            ival = backend->ForScript_GetLocalInt(&key);
        }
        if (g_VirtualMachine->StackPushInteger(ival) == 0)
            return VMError::StackOverflow;
    }
    else if (commandId == kGetLocalFloat)
    {
        if (backend != 0)
        {
            ScriptVariableKey &key = *(ScriptVariableKey *)locals.keyStorage;
            key.ScriptVariableKey_wstring(g_VirtualMachine->GetDword_0x0(), &name, 1);
            locals.fval = backend->ForScript_GetLocalFloat(&key);
        }
        if (g_VirtualMachine->StackPushFloat(locals.fval) == 0)
            return VMError::StackOverflow;
    }
    else
    {
        if (backend != 0)
        {
            ScriptVariableKey &key = *(ScriptVariableKey *)locals.keyStorage;
            key.ScriptVariableKey_wstring(g_VirtualMachine->GetDword_0x0(), &name, 1);
            result = backend->ForScript_GetLocalString(&key);
        }
        if (g_VirtualMachine->StackPushString(&result) == 0)
            return VMError::StackOverflow;
    }
    return 0;
}

// FUNCTION: 0x006D6500
int ClientScriptCommand::SETLOCALSTRING(int commandId, int argumentCount)
{
    ECBase::ECString name;
    float f = 0.0f;
    int intVal = 0;
    int objId;
    ECBase::ECString value("");

    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&name) == 0)
        return VMError::StackUnderflow;
    if (commandId == kSetLocalInt)
    {
        if (g_VirtualMachine->StackPopInteger(&intVal) == 0)
            return VMError::StackUnderflow;
    }
    else if (commandId == kSetLocalFloat)
    {
        if (g_VirtualMachine->StackPopFloat(&f) == 0)
            return VMError::StackUnderflow;
    }
    else
    {
        if (g_VirtualMachine->StackPopString(&value) == 0)
            return VMError::StackUnderflow;
    }

    ScriptVariableTable *backend = 0;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        if (obj->objectType == 4)
        {
            CCArea *target = reinterpret_cast<CCArea *>(obj->AsArea());
            backend = &target->variableTable;
        }
        else if (obj->objectType == 3)
        {
            CCModule *target = reinterpret_cast<CCModule *>(obj->AsModule());
            backend = &target->variableTable;
        }
        else if (obj->AsObject() != 0)
        {
            CCObject *target = reinterpret_cast<CCObject *>(obj->AsObject());
            backend = &target->scriptVariables;
        }
    }

    if (commandId == kSetLocalInt)
    {
        if (backend != 0)
        {
            unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
            ScriptVariableKey &key = *reinterpret_cast<ScriptVariableKey *>(keyStorage);
            key.ScriptVariableKey_wstring(g_VirtualMachine->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalInt(&key, intVal, 1, true);
        }
    }
    else if (commandId == kSetLocalFloat)
    {
        if (backend != 0)
        {
            unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
            ScriptVariableKey &key = *reinterpret_cast<ScriptVariableKey *>(keyStorage);
            key.ScriptVariableKey_wstring(g_VirtualMachine->GetDword_0x0(), &name, 1);
            backend->ForScript_SetLocalFloat(&key, f, 1, true);
        }
    }
    else if (backend != 0)
    {
        unsigned keyStorage[sizeof(ScriptVariableKey) / sizeof(unsigned)];
        ScriptVariableKey &key = *reinterpret_cast<ScriptVariableKey *>(keyStorage);
        key.ScriptVariableKey_wstring(g_VirtualMachine->GetDword_0x0(), &name, 1);
        backend->ForScript_SetLocalString(&key, &value, 1, true);
    }
    return 0;
}

// FUNCTION: 0x006D67A0
int ClientScriptCommand::SETOBJECTACTIVE(int id, int nArgs)
{
    unsigned int objectId;
    if (!g_VirtualMachine->StackPopObject((int *)&objectId))
        return VMError::StackUnderflow;
    int active = 0;
    if (nArgs >= 2 && !g_VirtualMachine->StackPopInteger(&active))
        return VMError::StackUnderflow;
    int animation = 0;
    if (nArgs >= 3 && !g_VirtualMachine->StackPopInteger(&animation))
        return VMError::StackUnderflow;
    int effect = 0;
    if (nArgs >= 4 && !g_VirtualMachine->StackPopInteger(&effect))
        return VMError::StackUnderflow;
    CCObject *object = g_clientExoApp->GetObjectById(objectId);
    if (object)
    {
        bool isActive = active != 0;
        SEffectsHolder *holder = static_cast<SEffectsHolder *>(object);
        int priority = holder->GetTopEffectAnimationPriority();
        if (isActive)
        {
            object->SetActive(1);
            if (animation && priority <= 0)
            {
                object->Play(animation, 1.0f, -1.0f, 1);
                AIMaster *ai = g_clientExoApp->aiMaster;
                Command *command = ai->commandHandler->NewCommand();
                int length = object->AnimationLength(animation);
                int delay = length - object->BlendLength(length, -2.0f);
                CDataArrays *data = new CDataArrays;
                data->SetInteger(0, delay);
                command->SetType(ScriptConst::COMMAND_TYPE_WAIT);
                command->data = data;
                command->isStatic = 1;
                object->AddCommand(command, 1, -1);
            }
        }
        else
        {
            if (animation && priority <= 0)
            {
                AIMaster *ai = g_clientExoApp->aiMaster;
                Command *command = ai->commandHandler->NewCommand();
                CDataArrays *data = new CDataArrays;
                data->SetInteger(0, animation);
                command->SetType(ScriptConst::COMMAND_TYPE_PLAY_ANIMATION);
                command->data = data;
                command->isStatic = 1;
                object->AddCommand(command, 1, -1);
                object->deactivationPending = 1;
                object->SetObjectInteractive(0);
            }
            else
                object->SetActive(0);
        }
        if (effect && animation && priority <= 0)
        {
            CGameEffect *e = new CGameEffect(4);
            if (e)
            {
                int length = 0;
                int type;
                if (animation)
                {
                    length = object->AnimationLength(animation);
                    type = ScriptConst::EFFECT_DURATION_TYPE_TEMPORARY;
                }
                else
                    type = ScriptConst::EFFECT_DURATION_TYPE_INSTANT;
                e->durationType = type;
                e->SetInteger(0, effect);
                e->duration = length;
                CGameEffect::SetCreatorFromObjectId(e, objectId);
                holder->AddEffect(e);
            }
        }
    }
    return 0;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D6AB0
int ClientScriptCommand::CLEARPERCEPTIONLIST(int commandId, int argumentCount)
{
    int obj;
    int r = g_VirtualMachine->StackPopObject(&obj);
    if (r == 0)
        return VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_ClearPerceptionList();
    return 0;
}

// FUNCTION: 0x006D6AF0
int ClientScriptCommand::GETM2DASTRING(int commandId, int argumentCount)
{
    int tableId = -1;
    ECBase::ECString name;
    ECBase::ECString value;
    ECBase::ECString resource;
    float fval = 0.0f;
    int row = 0;
    int ival = 0;
    ECBase::ECString tableName;
    if (!g_VirtualMachine->StackPopInteger(&tableId))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopString(&name))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopInteger(&row))
        return VMError::StackUnderflow;
    if (argumentCount > 3 && !g_VirtualMachine->StackPopString(&tableName))
        return VMError::StackUnderflow;
    C2DASource *src = 0;
    if (g_rules)
    {
        if (tableId != -1)
        {
            GdaStore *store = g_rules->gdaStore;
            src = store->FindTable(tableId);
        }
        else
        {
            GdaStore *store = g_rules->gdaStore;
            src = store->FindTableByName(&tableName);
        }
    }
    switch (commandId)
    {
    case kGetM2DAString:
        if (src)
            src->GetStringByRowId(row, name.Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &value);
        if (!g_VirtualMachine->StackPushString(&value))
            return VMError::StackOverflow;
        break;
    case kGetM2DAResource:
        if (src)
        {
            unsigned crc = name.Trim(DAT_00adee0c).ToLowerAscii().Crc32();
            src->GetStringByRowId(row, crc, &resource);
        }
        if (!g_VirtualMachine->StackPushResource(&resource))
            return VMError::StackOverflow;
        break;
    case kGetM2DAInt:
        if (src)
            src->GetIntByRowId(row, name.Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &ival);
        if (!g_VirtualMachine->StackPushInteger(ival))
            return VMError::StackOverflow;
        break;
    case kGetM2DAFloat:
        if (src)
            src->GetFloatByRowId(row, name.Trim(DAT_00adee0c).ToLowerAscii().Crc32(), &fval);
        if (!g_VirtualMachine->StackPushFloat(fval))
            return VMError::StackOverflow;
        break;
    }
    return 0;
}

// FUNCTION: 0x006D6FD0
int ClientScriptCommand::GETM2DAROWS(int commandId, int argumentCount)
{
    int tableId = -1;
    int value = 0;
    ECBase::ECString name;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return VMError::StackUnderflow;
    if (argumentCount > 1)
    {
        if (g_VirtualMachine->StackPopString(&name) == 0)
            return VMError::StackUnderflow;
    }
    C2DASource *table;
    if (tableId != -1)
        table = g_rules->gdaStore->FindTable(tableId);
    else
    {
        CRules *rules = g_rules;
        GdaStore *store = rules->gdaStore;
        table = static_cast<C2DASource *>(store->FindTableByName(&name));
    }
    if (table != 0)
        value = table->vf14();
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D70E0
int ClientScriptCommand::GETM2DACOLUMNS(int commandId, int argumentCount)
{
    int tableId = -1;
    int count = 0;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return VMError::StackUnderflow;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable((unsigned int)tableId);
    if (table != 0)
        count = table->GetColumnCount();
    int r = g_VirtualMachine->StackPushInteger(count);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7150
int ClientScriptCommand::GETPOSITION(int commandId, int argumentCount)
{
    int id;
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            obj = (CGameObject *)obj->AsObject();
            if (obj != 0)
            {
                if (obj->AsObject() != 0)
                {
                    CCObject *o = (CCObject *)obj;
                    if (commandId != kGetPosition)
                    {
                        if (commandId == kGetOrientation)
                            *(__m128 *)&v = *(__m128 *)&o->orientation;
                    }
                    else
                        *(__m128 *)&v = *(__m128 *)&o->position;
                }
            }
        }
    }
    return g_VirtualMachine->StackPushVector((float *)&v) != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth()

// FUNCTION: 0x006D7210
int ClientScriptCommand::SETORIENTATION(int commandId, int argumentCount)
{
    int obj;
    Math::Vector4f v;
    Math::Vector4f tmp;
    Math::Vector4f outPos;
    int reachable = 1;
    outPos.x = 0.0f;
    outPos.y = 0.0f;
    outPos.z = 0.0f;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopVector(&v.x) == 0)
        return VMError::StackUnderflow;
    if (commandId == kSetPosition)
    {
        if (g_VirtualMachine->StackPopInteger(&reachable) == 0)
            return VMError::StackUnderflow;
    }
    CCObject *o = (CCObject *)g_clientExoApp->GetGameObjectById(obj);
    if (o != 0)
    {
        if (o->AsObject() != 0)
        {
            CCObject *p = (CCObject *)o->AsObject();
            if (p != 0)
            {
                if (p->AsObject() != 0)
                {
                    switch (commandId)
                    {
                    case kSetOrientation:
                        *(__m128 *)&v = *(__m128 *)Vector3::Normalized((Vector3 *)&tmp, (const Vector3 *)&v);
                        p->SetOrientation((const __m128 *)&v);
                        break;
                    case kSetPosition:
                        if (reachable == 0 || p->objectType != 6)
                        {
                            p->SetPosition(&v, false);
                            return 0;
                        }
                        {
                            CCCreature *c = p->GetCreature();
                            CCArea *area = p->Area();
                            if (area != 0 && c != 0)
                            {
                                float minRadius = 0.0f;
                                int ok = area->GetSafeLocation(&v, 5.0f, c->Movement(), 1, &outPos, true, 0, minRadius);
                                if (ok == 1)
                                {
                                    c->SetPosition(&outPos, false);
                                    return 0;
                                }
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    return 0;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D73C0
int ClientScriptCommand::GETCURRENTSCRIPTNAME(int commandId, int argumentCount)
{
    CVirtualMachine *vm = g_VirtualMachine;
    ECBase::ECString *n = &vm->scripts[vm->nestingLevel].name;
    int r = vm->StackPushString(n);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D73F0
int ClientScriptCommand::GETRESREF(int, int)
{
    ECBase::ECString result;
    int objId;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            result = *reinterpret_cast<ECBase::ECString *>(obj->AsObject() + 0x1cc);
        }
        else
        {
            if (obj->objectType == 4)
            {
                char *p = reinterpret_cast<char *>(obj->AsArea()) + 0x18;
                result = CopyResRef(p + 0x68).GetBuffer();
            }
            else if (obj->objectType == 3)
            {
                char *p = reinterpret_cast<char *>(obj->AsModule()) + 0x18;
                result = CopyResRef(p + 0x68).GetBuffer();
            }
        }
    }
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D75B0
int ClientScriptCommand::GETATTACKTARGET(int commandId, int argumentCount)
{
    int id = 0xffffffff;
    int value = -1;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        if (commandId == kGetArea)
            value = obj->areaId;
        CCCreature *cd = obj->GetCreature();
        if (cd != 0 && commandId == kGetAttackTarget && cd->combatData != 0)
            value = cd->combatData->attackTargetId;
    }
    return g_VirtualMachine->StackPushObject(value) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7640
int ClientScriptCommand::RANDOMFLOAT(int commandId, int argumentCount)
{
    static unsigned int s_randomSeed;
    s_randomSeed = s_randomSeed * 0x343fd + 0x269ec3;
    int r = (int)((s_randomSeed >> 0x10) & 0x7fff);
    float f = (float)((double)r * 3.0518509447574615e-05);
    int ok = g_VirtualMachine->StackPushFloat(f);
    return ok != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth()

// FUNCTION: 0x006D76A0
int ClientScriptCommand::ISSTRINGEMPTY(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    CVirtualMachine *vm = g_VirtualMachine;
    int empty = s.size() == 0;
    if (vm->StackPushInteger(empty) == 0)
        return VMError::StackOverflow;
    return 0;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D7760
int ClientScriptCommand::GETOBJECTACTIVE(int commandId, int argumentCount)
{
    int skip;
    int objectId;
    int value;
    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return VMError::StackUnderflow;
    skip = -1;
    if (argumentCount > 1)
    {
        if (g_VirtualMachine->StackPopInteger(&skip) == 0)
            return VMError::StackUnderflow;
    }
    value = 0;
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0)
    {
        bool handled = true;
        switch (commandId)
        {
        case kGetObjectActive:
            value = (unsigned char)obj->IsActive() != 0;
            break;
        case kGetObjectInteractive:
            value = obj->interactive != 0;
            break;
        default:
            handled = false;
            break;
        }
        if (!handled)
        {
            CCCreature *c = obj->GetCreature();
            if (c != 0)
            {
                if (commandId != kGetWeaponStyle)
                {
                    if (commandId == kGetStealthEnabled)
                        value = c->stealthMode;
                }
                else
                    value = c->GetWeaponStyle();
            }
        }
    }
    if (g_VirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return VMError::StackOverflow;
}

// FUNCTION: 0x006D7840
int ClientScriptCommand::SETSTEALTHENABLED(int commandId, int argumentCount)
{
    int value = 0;
    int id;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
    if (argumentCount > 1)
    {
        if (g_VirtualMachine->StackPopInteger(&value) == 0)
            return VMError::StackUnderflow;
    }
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
    {
        CCCreature *c = obj->GetCreature();
        if (c != 0 && commandId == kSetStealthEnabled)
            c->SetStealthEnabled(value);
    }
    return 0;
}

// FUNCTION: 0x006D78C0
int ClientScriptCommand::SETPLACEABLESTATE(int commandId, int argumentCount)
{
    int obj;
    int state;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&state) == 0)
        return VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById((unsigned int)obj);
    if (p != 0)
        p->ForScript_SetPlaceableState(state, 0);
    return 0;
}

// FUNCTION: 0x006D7920
int ClientScriptCommand::GETPLACEABLESTATE(int commandId, int argumentCount)
{
    void *obj;
    int result = -1;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById((int)obj);
    if (p != 0)
        result = p->state;
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7980
int ClientScriptCommand::GETEFFECTID(int commandId, int argumentCount)
{
    CGameEffect *obj;
    if (g_VirtualMachine->StackPopEngineStructure(ScriptType::Effect - ScriptType::EngineStructure, (void **)&obj) == 0)
        return VMError::StackUnderflow;
    int v = -1;
    if (obj != 0)
        v = obj->id;
    if (g_VirtualMachine->StackPushInteger(v) == 0)
        return VMError::StackOverflow;
    if (obj != 0)
        delete obj;
    return 0;
}

// FUNCTION: 0x006D79E0
int ClientScriptCommand::ISEFFECTVALID(int commandId, int argumentCount)
{
    CGameEffect *obj = 0;
    if (g_VirtualMachine->StackPopEngineStructure(ScriptType::Effect - ScriptType::EngineStructure,
                                                  (void **)(int *)&obj) == 0)
        return VMError::StackUnderflow;
    int result = 1;
    if (obj == 0 || obj->effectType == ScriptConst::EFFECT_TYPE_INVALID || obj->invalid == 1)
        result = 0;
    if (g_VirtualMachine->StackPushInteger(result) == 0)
        return VMError::StackOverflow;
    if (obj != 0)
        delete obj;
    return 0;
}

// FUNCTION: 0x006D7A50
int ClientScriptCommand::GETCREATUREGORELEVEL(int commandId, int argumentCount)
{
    int objId;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    float level = 0.0f;
    CCCreature *c = g_clientExoApp->GetCreatureById(objId);
    if (c != 0 && c->appearance != 0)
        level = c->appearance->ForScript_GetCreatureGoreLevel();
    return g_VirtualMachine->StackPushFloat(level) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7AD0
int ClientScriptCommand::GETHERO(int commandId, int argumentCount)
{
    int hero = -1;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        hero = party->GetHero();
    }
    int r = g_VirtualMachine->StackPushObject(hero);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7B10
int ClientScriptCommand::ENGINE_SETIMMORTAL(int commandId, int argumentCount)
{
    int obj;
    int val;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&val) == 0)
        return VMError::StackUnderflow;
    CCObject *o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
    {
        Stub::ReturnFalse();
        o->ForScript_Engine_SetImmortal(val);
    }
    return 0;
}

// FUNCTION: 0x006D7B80
int ClientScriptCommand::GETPLACEABLETREASURERANK(int commandId, int argumentCount)
{
    int value = 0;
    void *obj;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById((unsigned int)obj);
    if (p != 0)
        value = p->treasureRank;
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7BE0
int ClientScriptCommand::GETOBJECTVISIBILITY(int commandId, int argumentCount)
{
    void *obj;
    int visible = 0;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    void *o = g_clientExoApp->GetObjectById((unsigned int)obj);
    if (o != 0)
        visible = ((unsigned char(__thiscall *)(void *))(*(void ***)o)[0x138 / 4])(o);
    int r = g_VirtualMachine->StackPushInteger(visible);
    return r != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth()

// FUNCTION: 0x006D7C50
int ClientScriptCommand::GETVISUALEFFECTID(int commandId, int argumentCount)
{
    CGameEffect *arr = 0;
    int val = 0;
    if (g_VirtualMachine->StackPopEngineStructure(ScriptType::Effect - ScriptType::EngineStructure, (void **)&arr) == 0)
        return VMError::StackUnderflow;
    if (arr != 0 && arr->effectType == 4)
        val = arr->GetInteger(0);
    int r = g_VirtualMachine->StackPushInteger(val);
    return r != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D7CB0
int ClientScriptCommand::SETTACTICENTRY(int commandId, int argumentCount)
{
    int idx;
    int obj;
    int b;
    int c;
    int d;
    int e;
    int f;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&idx) == 0)
        return VMError::StackUnderflow;
    idx = idx - 1;
    if (g_VirtualMachine->StackPopInteger(&b) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&c) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&d) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&e) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&f) == 0)
        return VMError::StackUnderflow;
    PartyTacticEntry *p = (PartyTacticEntry *)PartyTactics::EntryOf(obj, idx);
    if (p != 0)
    {
        p->enabled.Set(b != 0);

        p->target.Set(c);
        p->condition.Set(d);
        p->command.Set(e);
        p->commandParam.Set(f);
    }
    return 0;
}

// FUNCTION: 0x006D7DE0
int ClientScriptCommand::SETPRIMARYCONTROLLED(int commandId, int argumentCount)
{
    void *obj;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById((unsigned int)obj);
        creature->ForScript_SetControllable(true);
        if (creature != 0 && creature->controllable)
        {
            int click = creature->IsDead();
            if (click == 0)
                party->SetSelection((unsigned int)obj, (unsigned char)click, 1);
        }
    }
    return 0;
}

// FUNCTION: 0x006D7E60
int ClientScriptCommand::GETCREATUREBODYBAG(int commandId, int argumentCount)
{
    void *obj;
    unsigned int id = 0xffffffff;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById((unsigned int)obj);
    if (c != 0)
        id = c->bodyBagId;
    int r = g_VirtualMachine->StackPushObject((int)id);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7EC0
int ClientScriptCommand::GETOBJECTTYPE(int commandId, int argumentCount)
{
    int obj = -1;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    int result = ScriptConst::OBJECT_TYPE_INVALID;
    CGameObject *p = g_clientExoApp->GetGameObjectById(obj);
    if (p != 0)
    {
        unsigned char sh = p->objectType;
        result = 1 << (sh - 1);
    }
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7F30
int ClientScriptCommand::GETPLACEABLEBASETYPE(int commandId, int argumentCount)
{
    void *obj;
    unsigned int result = ScriptConst::PLACEABLE_TYPE_INVALID;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    CCPlaceable *p = g_clientExoApp->GetPlaceableById((int)obj);
    if (p != 0)
        result = p->baseType;
    return g_VirtualMachine->StackPushInteger(result) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D7F90
int ClientScriptCommand::GETBASEITEMTYPE(int commandId, int argumentCount)
{
    int itemId = 0xffffffff;
    unsigned int value = 0;
    if (g_VirtualMachine->StackPopObject(&itemId) == 0)
        return VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(itemId);
    if (item != 0)
        value = item->baseItemRow;
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D8000
int ClientScriptCommand::GETCREATURETREASURECATEGORY(int commandId, int argumentCount)
{
    void *obj;
    int value = 0;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById((int)obj);
    if (creature != 0)
        value = creature->treasureCategory;
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D8060
int ClientScriptCommand::GETPLACEABLETREASURECATEGORY(int commandId, int argumentCount)
{
    int value = 0;
    void *obj;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    CCPlaceable *placeable = g_clientExoApp->GetPlaceableById((unsigned int)obj);
    if (placeable != 0)
        value = placeable->treasureCategory;
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D80C0
int ClientScriptCommand::GETCREATURERACIALTYPE(int commandId, int argumentCount)
{
    void *obj;
    int racial = -1;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    CGameObject *go = g_clientExoApp->GetGameObjectById((int)obj);
    if (go != 0)
    {
        CCCreature *c = (CCCreature *)go->GetCreature();
        if (c != 0)
            racial = c->GetRacialType();
    }
    int pushed = g_VirtualMachine->StackPushInteger(racial);
    return pushed != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth()

// FUNCTION: 0x006D84E0
int ClientScriptCommand::ISCAMPAIGNLOADED(int commandId, int argumentCount)
{
    int result = 0;
    if (g_clientExoApp->GetModule() != 0)
    {
        if (g_clientExoApp->GetModule()->CurrentArea() != 0)
        {
            CCParty *party = g_clientExoApp->GetParty();
            if (!party->activePartyIds.empty())
                result = 1;
        }
    }
    int ok = g_VirtualMachine->StackPushInteger(result);
    return ok != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D8560
int ClientScriptCommand::GETITEMINEQUIPSLOT(int, int)
{
    struct
    {
        int slot;
        int type;
        CGameObject *gameObj;
        unsigned objId;
        int pair[2];
    } v;
    int defaultSlot = static_cast<int>(ScriptConst::INVALID_WEAPON_SET);
    v.slot = defaultSlot;
    v.gameObj = 0;
    int result = defaultSlot;
    if (!g_VirtualMachine->StackPopInteger(&v.type))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopObject((int *)&v.objId))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopInteger(&v.slot))
        return VMError::StackUnderflow;
    if ((unsigned)v.type > ScriptConst::INVENTORY_SLOT_DOG_COLLAR)
        goto end;
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    bool ok = objects->GetGameObject(v.objId, (int *)&v.gameObj);
    if (ok != DAT_00B59409)
        goto end;
    {
        CCCreature *body = v.gameObj->GetCreature();
        if (!body)
            goto end;
        SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> *attr = &body->equipment;
        if (!attr->Get())
            goto end;
        if (v.slot >= attr->Get()->GetSetCount() || v.slot < 0)
            goto end;
        CCItem *item = 0;
        if (v.type == ScriptConst::INVENTORY_SLOT_MAIN)
        {
            v.pair[0] = ScriptConst::INVENTORY_SLOT_BITE;
            v.pair[1] = defaultSlot;
            EquipSlotKey key(v.pair);
            item = attr->Get()->GetItemAt(*(const ItemLocationKey *)&key);
        }
        if (!item)
        {
            v.pair[0] = v.type;
            v.pair[1] = v.slot;
            EquipSlotKey key(v.pair);
            item = attr->Get()->GetItemAt(*(const ItemLocationKey *)&key);
            if (!item)
                goto end;
        }
        if (item->defaultAmmo.Get())
            goto end;
        result = (int)item->CGameObject_data.Get();
    }
end:
    return g_VirtualMachine->StackPushObject(result) ? 0 : VMError::StackOverflow;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D86F0
int ClientScriptCommand::GETSELECTEDCHARACTER(int commandId, int argumentCount)
{
    unsigned value = 0xffffffff;
    int index;
    if (g_VirtualMachine->StackPopInteger(&index) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->GetParty() != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        value = party->selectedIds[index];
    }
    int r = g_VirtualMachine->StackPushObject(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D8780
int ClientScriptCommand::GETCONTROLLEDCHARACER(int commandId, int argumentCount)
{
    unsigned value = 0xffffffff;
    int index;
    if (g_VirtualMachine->StackPopInteger(&index) == 0)
        return VMError::StackUnderflow;
    if (g_clientExoApp->GetParty() != 0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        value = party->activePartyIds[index];
    }
    int r = g_VirtualMachine->StackPushObject(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth()

// FUNCTION: 0x006D8810
int ClientScriptCommand::PERFORMDIALOG(int commandId, int argumentCount)
{
    void *obj;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString text;
    if (g_VirtualMachine->StackPopString(&text) == 0)
        return VMError::StackUnderflow;
    GameModeController *gmc = g_clientExoApp->gameModeController;
    if (gmc != 0 && gmc->currentModeObject != 0)
    {
        CCCreature *creature = GetControlledCreature();
        if (creature != 0)
        {
            int v = (int)creature->CGameObject_data.Get();
            void *o = (void *)gmc->field_0xAC;
            typedef void(__thiscall * OrdersTalkFn)(void *, int, int, ECBase::ECString *);
            ((OrdersTalkFn)&Orders::Talk)(o, v, (int)obj, &text);
        }
    }
    return 0;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D8900
int ClientScriptCommand::GETISDEAD(int commandId, int argumentCount)
{
    int value = 0;
    int obj = 0xffffffff;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCObject *object = g_clientExoApp->GetObjectById(obj);
    if (object != 0 && object->GetCreature() != 0)
    {
        CCCreature *creature = object->GetCreature();
        if (creature->stats.Get() != 0)
            value = creature->IsDead();
    }
    int r = g_VirtualMachine->StackPushInteger(value);
    return (r != 0) ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D89A0
int ClientScriptCommand::GETPARTYSIZE(int commandId, int argumentCount)
{
    int count = 0;
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        int n = party->activePartyIds.InlineSize();
        count = n;
    }
    int r = g_VirtualMachine->StackPushInteger(count);
    return r != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth()

// FUNCTION: 0x006D89F0
int ClientScriptCommand::FLOATTOSTRING(int commandId, int argumentCount)
{
    float value = 0.0f;
    ECBase::ECString fmt;
    ECBase::ECString out;
    int width;
    int precision;
    if (g_VirtualMachine->StackPopFloat(&value) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&width) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&precision) == 0)
        return VMError::StackUnderflow;
    if (width <= 18)
    {
        if (width < 0)
            width = 0;
    }
    else
    {
        width = 18;
    }
    if (precision <= 9)
    {
        if (precision < 0)
            precision = 0;
    }
    else
    {
        precision = 9;
    }
    if (width >= 10)
        ECBase::ECString::Format(&fmt, L"%%%2d.%02df", width, precision);
    else
        ECBase::ECString::Format(&fmt, L"%%%1d.%02df", width, precision);
    const wchar_t *format = fmt.c_str();
    ECBase::ECString::Format(&out, (unsigned short *)format, value);
    if (g_VirtualMachine->StackPushString(&out) == 0)
        return VMError::StackOverflow;
    return 0;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D8BA0
int ClientScriptCommand::ISHOSTILETOPLAYER(int commandId, int argumentCount)
{
    int value = 0;
    void *obj;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById((unsigned int)obj);
    if (creature != 0)
        value = creature->isHostile.Get();
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth()

// FUNCTION: 0x006D8C10
int ClientScriptCommand::GETMODULE(int commandId, int argumentCount)
{
    int obj = -1;
    CCModule *m = g_clientExoApp->GetModule();
    if (m != 0)
    {
        obj = m->CGameObject_data.Get();
    }
    int r = g_VirtualMachine->StackPushObject(obj);
    return r != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D8C50
int ClientScriptCommand::SETCREATUREPROPERTY(int commandId, int argumentCount)
{
    int objId;
    int value;
    float f;
    int mode;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&value) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopFloat(&f) == 0)
        return VMError::StackUnderflow;
    mode = ScriptConst::PROPERTY_VALUE_TOTAL;
    if (g_VirtualMachine->StackPopInteger(&mode) == 0)
        return VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById(objId);
    if (c == 0)
        return 0;
    if (c->stats.Get() == 0)
        return 0;
    switch (mode)
    {
    case ScriptConst::PROPERTY_VALUE_TOTAL:
    case ScriptConst::PROPERTY_VALUE_BASE:
        c->stats.Get()->SetBase(value, f, 1);
        return 0;
    case ScriptConst::PROPERTY_VALUE_CURRENT:
        c->stats.Get()->SetCurrent(value, f, 1);
        return 0;
    case ScriptConst::PROPERTY_VALUE_MODIFIER:
        c->stats.Get()->SetModifier(value, f, 1);
    }
    return 0;
}

#pragma inline_depth()

// FUNCTION: 0x006D8D80
int ClientScriptCommand::SETOBJECTTAG(int commandId, int argumentCount)
{
    int objId;
    ECBase::ECString tag;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&tag) == 0)
        return VMError::StackUnderflow;
    CCModule *module = g_clientExoApp->GetModule();
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objId);
    if (tag.size() > 0 && obj != 0 && module != 0)
    {
        if ((CCObject *)obj->AsObject() != 0)
        {
            int value = obj->CGameObject_data.Get();
            CCObject *o = (CCObject *)obj->AsObject();
            module->RemoveNamedSlot(&o->tagText, value);
            ((CCObject *)obj->AsObject())->SetTag(&tag);
            value = obj->CGameObject_data.Get();
            o = (CCObject *)obj->AsObject();
            module->SetNamedSlot(&o->tagText, value);
        }
    }
    return 0;
}

// FUNCTION: 0x006D8EF0
int ClientScriptCommand::CHECKLINEOFSIGHTOBJECT(int commandId, int argumentCount)
{
    int idA;
    int idB;
    Math::Vector4f vB;
    Math::Vector4f vA;
    vA.x = 0;
    vA.y = 0;
    vA.z = 0;
    vB.x = 0;
    vB.y = 0;
    vB.z = 0;
    int los = 0;
    if (g_VirtualMachine->StackPopObject(&idA) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopObject(&idB) == 0)
        return VMError::StackUnderflow;
    CGameObject *a, *b;
    a = g_clientExoApp->GetGameObjectById(idA);
    b = g_clientExoApp->GetGameObjectById(idB);
    if (a != 0 && ((CCObject *)a->AsObject()) != 0 && b != 0 && ((CCObject *)b->AsObject()) != 0)
    {
        CCArea *area = ((CCObject *)a->AsObject())->Area();
        vA.v = ((CCObject *)a->AsObject())->position.v;
        if (area != 0 && area->CGameObject_data.Get() != ((CCObject *)b->AsObject())->areaId)
            return g_VirtualMachine->StackPushInteger(0) != 0 ? 0 : VMError::StackOverflow;
        {
            vB.v = ((CCObject *)b->AsObject())->position.v;
            if (area != 0)
            {
                vA.z = vA.z + g_lineOfSightEyeHeight;
                vB.z = vB.z + g_lineOfSightEyeHeight;
                los = area->LineOfSight(&vA, &vB, 0, -1, 0x24);
            }
        }
    }
    return g_VirtualMachine->StackPushInteger(los) != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D9200
int ClientScriptCommand::GETREMAININGCOOLDOWN(int commandId, int argumentCount)
{
    int objectId = 0xffffffff;
    int cooldownId;
    float remaining;

    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return VMError::StackUnderflow;
    cooldownId = 0;
    if (g_VirtualMachine->StackPopInteger(&cooldownId) == 0)
        return VMError::StackUnderflow;
    ECBase::ECString name;
    if (argumentCount >= 3)
    {
        if (g_VirtualMachine->StackPopString(&name) == 0)
            return VMError::StackUnderflow;
    }
    remaining = 0.0f;
    CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0)
    {
        CCCreatureStats *sb = creature->stats.Get();
        remaining = sb->ForScript_GetRemainingCooldown(cooldownId, (unsigned int)&name);
    }
    if (g_VirtualMachine->StackPushFloat(remaining) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D9330
int ClientScriptCommand::GETITEMMATERIALTYPE(int commandId, int argumentCount)
{
    int obj = 0xffffffff;
    int value = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById(obj);
    if (item != 0)
        value = item->materialType.Get();
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D93A0
int ClientScriptCommand::DOAREATRANSITION(int commandId, int argumentCount)
{
    ECBase::ECString areaTag;
    ECBase::ECString waypointTag;
    unsigned int result = 0;
    if (g_VirtualMachine->StackPopString(&areaTag) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&waypointTag) == 0)
        return VMError::StackUnderflow;
    ArrivalPoint arrival;
    arrival.areaTag = areaTag;
    arrival.waypointTag = waypointTag;
    arrival.flags7C = selfId;
    if (g_clientExoApp->GetModule() != 0)
        result = g_clientExoApp->GetModule()->ForScript_DoAreaTransition(&arrival);
    if (g_VirtualMachine->StackPushInteger(result) == 0)
        return VMError::StackOverflow;
    return 0;
}

// FUNCTION: 0x006D9570
int ClientScriptCommand::GETCREATURERANK(int commandId, int argumentCount)
{
    int obj = -1;
    int value = 0;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    CCCreature *c = g_clientExoApp->GetCreatureById((unsigned int)obj);
    if (c != 0)
        value = c->rank.Get();
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth()

// FUNCTION: 0x006D95E0
int ClientScriptCommand::GETMONEY(int commandId, int argumentCount)
{
    void *obj;
    int value = 0;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    CGameObject *go = g_clientExoApp->GetGameObjectById((int)obj);
    if (go == 0)
        goto push;
    if (go->objectType == 6)
    {
        CCCreature *p = go->GetCreature();
        if (p == 0)
            goto push;
        value = p->inventory.Get()->money.Get()->total.Get();
    }
    else
    {
        if (go->objectType != 0x0a)
            goto push;
        CCPlaceable *p = go->AsPlaceable();
        if (p == 0)
            goto push;
        CCItem *item = p->inventory.Get()->GetItemAt(ItemLocation::s_invalidLocation);
        if (item == 0 || item->baseItemRow != 0x11)
            goto push;
        value = item->stackSize.Get();
    }
push:
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D96B0
int ClientScriptCommand::FIREPROJECTILE(int commandId, int argumentCount)
{
    int a = 0;
    if (g_VirtualMachine->StackPopInteger(&a) == 0)
        return VMError::StackUnderflow;
    Math::Vector4f v1;
    v1.x = 0.0f;
    v1.y = 0.0f;
    v1.z = 0.0f;
    if (g_VirtualMachine->StackPopVector(&v1.x) == 0)
        return VMError::StackUnderflow;
    Math::Vector4f v2;
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 0.0f;
    if (commandId == kFireProjectileToPosition && g_VirtualMachine->StackPopVector(&v2.x) == 0)
        return VMError::StackUnderflow;
    int b = -1;
    if (commandId == kFireProjectileAtObject && g_VirtualMachine->StackPopObject(&b) == 0)
        return VMError::StackUnderflow;
    int c = 0;
    if (g_VirtualMachine->StackPopInteger(&c) == 0)
        return VMError::StackUnderflow;
    int d = 0;
    if (commandId == kFireProjectileToPosition && g_VirtualMachine->StackPopInteger(&d) == 0)
        return VMError::StackUnderflow;
    int e = -1;
    if (g_VirtualMachine->StackPopObject(&e) == 0)
        return VMError::StackUnderflow;
    int r = -1;
    if (a != 0)
    {
        CProjectileManager *mgr = g_clientExoApp->projectileManager;
        CProjectile *p = mgr->NewProjectile();
        r = p->CGameObject_data.Get();
        p->projectileRow = a;
        *(__m128 *)&p->sourcePosition = *(__m128 *)&v1;
        *(__m128 *)&p->destination = *(__m128 *)&v2;
        p->targetId = b;
        p->attachedVfxRow = c;
        p->wideAngle = d != 0;
        p->eventTargetId = e;
        CCItem *item = g_clientExoApp->GetItemById(b);
        if (item == 0 || item->GetArea() == 0)
            g_clientExoApp->GetControlledCreatureArea();
        mgr->AddProjectile(p, 0);
        p->state = 2;
    }
    return g_VirtualMachine->StackPushObject(r) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D9890
int ClientScriptCommand::GETITEMVALUE(int commandId, int argumentCount)
{
    int value = 0;
    void *obj;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    CCItem *item = g_clientExoApp->GetItemById((unsigned int)obj);
    if (item != 0)
        value = item->cost.Get();
    int r = g_VirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D99F0
int ClientScriptCommand::PRINTTOLOG(int commandId, int argumentCount)
{
    ECBase::ECString s;
    int n = 0;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&n) == 0)
        return VMError::StackUnderflow;
    ((CClientVirtualMachineCommands *)this)->LogScriptOutput(&s, n);
    return 0;
}

#pragma inline_depth()

// FUNCTION: 0x006D9AC0
int ClientScriptCommand::ASSERT(int commandId, int argumentCount)
{
    ECBase::ECString message;
    int line;
    if (g_VirtualMachine->StackPopInteger(&line) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopString(&message) == 0)
        return VMError::StackUnderflow;
    CVirtualMachineScript *script = &g_VirtualMachine->scripts[g_VirtualMachine->nestingLevel];
    ECBase::ECString source(script != 0 ? script->name : ECBase::ECString(L""));
    ECBase::ECString::Format(&message, L"SCRIPT ASSERT (%s.nsc):%s", source.c_str(), message.c_str());
    return 0;
}

// FUNCTION: 0x006D9C30
int ClientScriptCommand::GETCURRENTHEALTH(int commandId, int argumentCount)
{
    int value = 0;
    int id = 0xffffffff;
    if (g_VirtualMachine->StackPopObject(&id) == 0)
        return VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0 && obj->GetCreature() != 0)
    {
        CCCreature *cr = obj->GetCreature();
        if (cr->stats.Get() != 0)
        {
            value =
                (int)LookupCreaturePropCurrent(cr->stats.Get()->properties, ScriptConst::PROPERTY_DEPLETABLE_HEALTH);
        }
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D9D20
int ClientScriptCommand::GETARMOUR(int commandId, int argumentCount)
{
    int value = 0;
    int objectId = 0xffffffff;
    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return VMError::StackUnderflow;
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0 && obj->GetCreature() != 0)
    {
        CCCreature *creature = obj->GetCreature();
        if (creature->GetStats() != 0)
        {
            value =
                (int)LookupCreaturePropTotal(creature->stats.Get()->properties, ScriptConst::PROPERTY_ATTRIBUTE_ARMOR);
        }
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth(0)

// FUNCTION: 0x006D9F50
int ClientScriptCommand::GETCREATUREPROPERTY(int commandId, int argumentCount)
{
    float value = -1.0f;
    int r = CClientVirtualMachineCommands::PopCreaturePropertyValue(&value);
    if (r != 0)
        return r;
    r = g_VirtualMachine->StackPushFloat(value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006D9F90
int ClientScriptCommand::GETCOMMANDQUEUESIZE(int commandId, int argumentCount)
{
    unsigned int value = 0;
    void *obj;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return VMError::StackUnderflow;
    CCObject *target = g_clientExoApp->GetObjectById((unsigned int)obj);
    if (target != 0)
    {
        value = target->commandQueue.size();
    }
    int r = g_VirtualMachine->StackPushInteger((int)value);
    return r != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth()

// FUNCTION: 0x006DA000
int ClientScriptCommand::SETNUMTACTICS(int commandId, int argumentCount)
{
    int obj;
    int count;
    int flag;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&count) == 0)
        return VMError::StackUnderflow;
    flag = 0;
    if (argumentCount > 2)
    {
        if (g_VirtualMachine->StackPopInteger(&flag) == 0)
            return VMError::StackUnderflow;
    }
    PartyTactics *tactics = PartyTactics::Of(obj);
    if (tactics != 0)
    {
        int oldCount = tactics->tacticsList.GetValueAddress()->size();
        int diff = count - oldCount;
        tactics->SetNumTactics(count);
        if (diff > 0 && flag != 0)
        {
            CCParty *party = g_clientExoApp->GetParty();
            party->notifications.AddTacticsSlotAlert(obj, diff);
        }
    }
    return 0;
}

#pragma inline_depth(0)

// FUNCTION: 0x006DA0D0
int ClientScriptCommand::INTRIGGER(int commandId, int argumentCount)
{
    int creatureId;
    unsigned int value;
    if (g_VirtualMachine->StackPopObject(&creatureId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopObject((int *)&value) == 0)
        return VMError::StackUnderflow;
    int flag = 0;
    ECBase::ECDynArray<unsigned int> *list = 0;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
    {
        list = &creature->triggerSet;
        if (list != 0)
            flag = list->VectorContains(value);
    }
    int r = g_VirtualMachine->StackPushInteger(flag);
    return r != 0 ? 0 : VMError::StackOverflow;
}

// FUNCTION: 0x006DA160
int ClientScriptCommand::ISPERCEIVING(int commandId, int argumentCount)
{
    int creatureId;
    int key;
    int value = 0;
    if (g_VirtualMachine->StackPopObject(&creatureId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopObject(&key) == 0)
        return VMError::StackUnderflow;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
    {
        int k = key;
        value = creature->perceivedIds.Contains(&k);
    }
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : VMError::StackOverflow;
}

#pragma inline_depth()

// FUNCTION: 0x006DA300
int ClientScriptCommand::COMMANDMOVETOOBJECT(int commandId, int argumentCount)
{
    struct MoveCommand
    {
        Command *value;
    };
    MoveCommand current = MoveCommand();
    Command *held = current.value;
    int targetId;
    int flag1;
    int flag5;
    float distance;
    if (g_VirtualMachine->StackPopObject(&targetId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&flag1) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopFloat(&distance) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&flag5) == 0)
        return VMError::StackUnderflow;

    AIMaster *ai = g_clientExoApp->aiMaster;
    CSCommandHandler *handler = ai->commandHandler;
    if (handler != 0)
    {
        current.value = handler->NewCommand();
        held = current.value;
        CDataArrays *data = new CDataArrays;
        data->SetObject(0, targetId);
        data->SetFlag(1, flag1);
        data->SetFloat(0, distance);
        data->SetFloat(1, distance);
        data->SetFlag(5, flag5);
        current.value->SetType(ScriptConst::COMMAND_TYPE_MOVE_TO_OBJECT);
        current.value->data = data;
    }
    if (g_VirtualMachine->StackPushEngineStructure(ScriptType::Command - ScriptType::EngineStructure, current.value) ==
        0)
        return VMError::StackOverflow;
    ((CommandPool *)(this))->ReleaseCommand(&held);
    return 0;
}

// FUNCTION: 0x006DA490
int ClientScriptCommand::GETITEMSININVENTORY(int commandId, int argumentCount)
{
    ECBase::ECDynArray<unsigned int> items;
    int filter = 0;
    int mode = 1;
    ECBase::ECString tag;
    int object = -1;
    if (!g_VirtualMachine->StackPopObject(&object))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopInteger(&mode))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopInteger(&filter))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopString(&tag))
        return VMError::StackUnderflow;
    CGameObject *obj = g_clientExoApp->GetGameObjectById(object);
    if (obj)
    {
        if (obj->objectType == DAT_00B593FC)
        {
            CCCreature *creature = (CCCreature *)obj->GetCreature();
            if (creature && creature->equipment.Get())
            {
                if (mode > 0)
                {
                    ItemIteratorHandle it((ItemLocation *)creature->equipment.Get());
                    for (;;)
                    {
                        if (!(it.handle ? (unsigned char)((ItemIteratorImpl *)it.handle)->IsValid() : false))
                            break;
                        if (it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0)
                        {
                            if ((!filter ||
                                 (it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0)->baseItemRow == filter) &&
                                (!tag.size() ||
                                 (it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0)->tagText == tag))
                            {
                                unsigned int id = it.handle ? ((ItemIteratorImpl *)it.handle)->CurrentId() : -1;
                                items.push_back(id);
                            }
                        }
                        if (it.handle)
                            ((ItemIteratorImpl *)it.handle)->Next();
                    }
                }
                if (mode != 2)
                {
                    ItemIteratorHandle it((ItemLocation *)creature->inventory.Get());
                    for (;;)
                    {
                        if (!(it.handle ? (unsigned char)((ItemIteratorImpl *)it.handle)->IsValid() : false))
                            break;
                        if (it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0)
                        {
                            if ((!filter ||
                                 (it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0)->baseItemRow == filter) &&
                                (!tag.size() ||
                                 (it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0)->tagText == tag))
                            {
                                unsigned int id = it.handle ? ((ItemIteratorImpl *)it.handle)->CurrentId() : -1;
                                items.push_back(id);
                            }
                        }
                        if (it.handle)
                            ((ItemIteratorImpl *)it.handle)->Next();
                    }
                }
            }
        }
        else if (obj->objectType == DAT_00B59400)
        {
            CCPlaceable *placeable = obj->AsPlaceable();
            if (placeable && placeable->inventory.Get())
            {
                ItemIteratorHandle it((ItemLocation *)placeable->inventory.Get());
                for (;;)
                {
                    if (!(it.handle ? (unsigned char)((ItemIteratorImpl *)it.handle)->IsValid() : false))
                        break;
                    if (it.handle ? ((ItemIteratorImpl *)it.handle)->Current() : 0)
                    {
                        unsigned int id = it.handle ? ((ItemIteratorImpl *)it.handle)->CurrentId() : -1;
                        items.push_back(id);
                    }
                    if (it.handle)
                        ((ItemIteratorImpl *)it.handle)->Next();
                }
            }
        }
    }
    ScriptArray *arr = new ScriptArray(&items);
    if (!g_VirtualMachine->StackPushArray(arr))
        return VMError::StackOverflow;
    delete arr;
    return 0;
}

// FUNCTION: 0x006DA8F0
int ClientScriptCommand::GETPERCEIVEDCREATURELIST(int commandId, int argumentCount)
{
    int objectId;
    int mode;
    if (g_VirtualMachine->StackPopObject(&objectId) == 0)
        return VMError::StackUnderflow;
    if (g_VirtualMachine->StackPopInteger(&mode) == 0)
        return VMError::StackUnderflow;
    ECBase::ECDynArray<unsigned int> list;
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0)
    {
        if (obj->GetCreature() != 0)
        {
            list = obj->GetCreature()->ForScript_GetPerceivedCreatureList(mode);
        }
    }
    ScriptArray *arr = new ScriptArray(&list);
    if (g_VirtualMachine->StackPushArray(arr) == 0)
        return VMError::StackOverflow;
    delete arr;
    return 0;
}

// FUNCTION: 0x006DAA60
int ClientScriptCommand::GETPARTYLIST(int commandId, int argumentCount)
{
    void *popped;
    if (g_VirtualMachine->StackPopObject((int *)&popped) == 0)
        return VMError::StackUnderflow;
    ECBase::ECDynArray<unsigned int> ids;
    CCPlayer *player = g_clientExoApp->player;
    if (player != 0)
    {
        CCParty *party = player->party;
        if (party != 0)
            ids = party->activePartyIds;
    }
    ScriptArray *p = new ScriptArray(&ids);
    if (g_VirtualMachine->StackPushArray(p) == 0)
        return VMError::StackOverflow;
    delete p;
    return 0;
}

// FUNCTION: 0x006DAB80
int ClientScriptCommand::GETNEARESTOBJECTBYTAG(int commandId, int argumentCount)
{
    int object = -1;
    ECBase::ECString tag;
    int type = -1;
    int filter = 0;
    ECBase::ECDynArray<unsigned int> objects;
    ECBase::ECDynArray<unsigned int> ids;
    Vector3f position;
    CScriptLocation *location = 0;
    if (commandId == kGetNearestObject || commandId == kGetNearestObjectByTag ||
        commandId == kGetNearestObjectByGroup || commandId == kGetNearestObjectByHostility)
    {
        if (!g_VirtualMachine->StackPopObject(&object))
            return VMError::StackUnderflow;
    }
    else if (commandId == kGetNearestObjectToLocation)
    {
        location = new CScriptLocation;
        if (!g_VirtualMachine->StackPopEngineStructure(ScriptType::Location - ScriptType::EngineStructure,
                                                       (void **)(int *)&location))
            return VMError::StackUnderflow;
    }
    if (commandId == kGetNearestObjectByTag)
    {
        if (!g_VirtualMachine->StackPopString(&tag))
            return VMError::StackUnderflow;
    }
    else if (commandId == kGetNearestObjectByGroup)
    {
        if (!g_VirtualMachine->StackPopInteger(&type))
            return VMError::StackUnderflow;
    }
    else if (commandId == kGetNearestObjectByHostility)
    {
        if (!g_VirtualMachine->StackPopInteger(&filter))
            return VMError::StackUnderflow;
    }
    int mask;
    int count;
    if (!g_VirtualMachine->StackPopInteger(&mask))
        return VMError::StackUnderflow;
    if (!g_VirtualMachine->StackPopInteger(&count))
        return VMError::StackUnderflow;
    if (count <= 0)
        count = 1;
    if (commandId == kGetNearestObject || commandId == kGetNearestObjectByTag ||
        commandId == kGetNearestObjectByGroup || commandId == kGetNearestObjectByHostility)
    {
        int a = 0;
        if (!g_VirtualMachine->StackPopInteger(&a))
            return VMError::StackUnderflow;
        int b = 0;
        if (!g_VirtualMachine->StackPopInteger(&b))
            return VMError::StackUnderflow;
        int c = 0;
        if ((commandId == kGetNearestObject && argumentCount > 5) || argumentCount > 6)
            if (!g_VirtualMachine->StackPopInteger(&c))
                return VMError::StackUnderflow;
        CCObject *obj = g_clientExoApp->GetObjectById(object);
        if (obj)
        {
            CCArea *area = obj->Area();
            if (area)
                objects = area->GetNearestObjects(obj, mask, count, &tag, type, filter, a, b, c);
        }
    }
    else if (commandId == kGetNearestObjectToLocation)
    {
        CClientExoApp *app = g_clientExoApp;
        Math::Vector4f tmp;
        tmp.x = location->position.x;
        tmp.y = location->position.y;
        tmp.z = location->position.z;
        _mm_store_ps(&position.x, _mm_load_ps(&tmp.x));
        int areaId = location->area;
        CCArea *area = (CCArea *)(app->GetGameObjectById(areaId));
        if (area)
            objects = area->GetNearestObjectsToLocation((Vector3 *)&position, mask, count);
    }
    int size = objects.size();
    int n;
    if (size < count)
    {
        size = objects.size();
        n = size;
    }
    else
    {
        n = count;
    }
    ids.resize(n);
    for (int i = 0; i < n; ++i)
        *(unsigned int *)ids.At(i) = *(unsigned int *)objects.At(i);
    ScriptArray *result = new ScriptArray(&ids);
    if (!g_VirtualMachine->StackPushArray(result))
        return VMError::StackOverflow;
    if (result)
        delete result;
    if (location)
    {
        CScriptLocation *p = location;
        delete p;
        location = 0;
    }
    return 0;
}

// FUNCTION: 0x006DB040
int ClientScriptCommand::GETOBJECTSINAREA(int commandId, int argumentCount)
{
    int areaId;
    if (g_VirtualMachine->StackPopObject(&areaId) == 0)
        return VMError::StackUnderflow;
    ECBase::ECDynArray<unsigned int> *target = 0;
    ECBase::ECDynArray<unsigned int> objects;
    if (commandId == kGetObjectsInArea)
    {
        ECBase::ECString tag;
        if (argumentCount > 1 && g_VirtualMachine->StackPopString(&tag) == 0)
            return VMError::StackUnderflow;
        CCArea *area = g_clientExoApp->GetAreaById(areaId);
        if (area != 0)
        {
            if (tag.empty())
                target = &area->objectIds;
            else
                g_clientExoApp->GetModule()->GetObjectsInAreaByTag(&tag, (int)area, &objects);
        }
    }
    else
    {
        CCAreaOfEffectObject *aoe = (CCAreaOfEffectObject *)g_clientExoApp->GetAreaOfEffectObjectById(areaId);
        if (aoe != 0)
            aoe->GetCreaturesInside(&objects);
    }
    if (target == 0)
        target = &objects;
    ScriptArray *arr = new ScriptArray(target);
    if (g_VirtualMachine->StackPushArray(arr) == 0)
        return VMError::StackOverflow;
    delete arr;
    return 0;
}

// FUNCTION: 0x006DB1F0
int ClientScriptCommand::GETEFFECTS(int effectType, int argc)
{
    int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return VMError::StackUnderflow;
    int type;
    if (g_VirtualMachine->StackPopInteger(&type) == 0)
        return VMError::StackUnderflow;
    int flag;
    if (g_VirtualMachine->StackPopInteger(&flag) == 0)
        return VMError::StackUnderflow;
    if (flag == -1)
        flag = 0;
    int creator = -1;
    if (argc > 3)
    {
        if (g_VirtualMachine->StackPopObject(&creator) == 0)
            return VMError::StackUnderflow;
    }
    int durationType = ScriptConst::EFFECT_DURATION_TYPE_INVALID;
    if (argc > 4)
    {
        if (g_VirtualMachine->StackPopInteger(&durationType) == 0)
            return VMError::StackUnderflow;
    }
    int effectId = -1;
    if (argc > 5)
    {
        if (g_VirtualMachine->StackPopInteger(&effectId) == 0)
            return VMError::StackUnderflow;
    }
    CGameObject *go = g_clientExoApp->GetGameObjectById(obj);
    EffectsHolder *holder = 0;
    if (go != 0)
        holder = (EffectsHolder *)go->AsEffectsHolder();
    ScriptArray::StructureArray *vec = new ScriptArray::StructureArray();
    if (holder != 0)
        holder->CollectMatchingEffects(vec, type, creator, flag, effectId, durationType);
    if (effectType == kGetEffects)
    {
        ScriptArray *arr = new ScriptArray(ScriptType::Effect - ScriptType::EngineStructure, vec);
        if (g_VirtualMachine->StackPushArray(arr) == 0)
            return VMError::StackOverflow;
        delete arr;
    }
    else if (effectType == kHasEffects)
    {
        unsigned int n = vec->size();
        int r = 0u < n;
        if (g_VirtualMachine->StackPushInteger(r) == 0)
            return VMError::StackOverflow;
    }
    delete vec;
    return 0;
}
