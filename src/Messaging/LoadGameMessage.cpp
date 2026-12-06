// The original translation unit of the object 0x006169F0..0x00616F50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#define FADE_MAX(x) ((x) > 0.0f ? (x) : 0.0f)
#define FADE_MIN(x) ((x) < 1.0f ? (x) : 1.0f)
#include "LoadGameMessage.h"
#include "ECBase/ECString.h"
#include "Messages/DataStream.h"
#include "Console/Console.h"
#include "CVirtualMachine.h"
#include "CCPlayer.h"
#include "CCModule.h"
#include "ECResMan/ResMan.h"
#include "Inventory.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "GraphicsStructures/Font.h"
#include "Multithreading/ScopedLock.h"
#include "WideStringStream.h"
#include "Resources.h"
#include "Console/TemplateConsoleFunc.h"
#include <vector>
#include <string>
#include "ECBase/ECDynArrayOps.h"
#include "CCObject.h"
#include "CResGFF.h"
#include "CResRef.h"
#include "ECResMan/NameList.h"
#include "CCCreature.h"
#include "CCCombatData.h"
#include "AnimationEvent.h"
#include "CCPlaceable.h"
#include "ItemMove.h"
#include "CCAreaOfEffectObject.h"
#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include <xmmintrin.h>
#include "CGameObject.h"
#include "AnimBase.h"
#include "EffectsHolder.h"
#include "Math/Vector3.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "CRoom.h"
#include "CGameEffect.h"
#include "AIMaster.h"
#include "EffectList.h"
#include "Gff4/StructReader.h"
#include "Quaternion.h"
#include "ECBase/ECDynArray.h"
#include "CScriptEvent.h"
#include "CRules.h"
#include <dao_x87.h>
#include "Math/Vector4f.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"
#include "EffectMatcherVector.h"
#include "CurrentActionQueue.h"
#include "CSCommandHandler.h"
#include "CDataArrays.h"
#include "CSSubActionHandler.h"
#include "SubAction.h"
#include "EclipseGame.h"
#include "ClientAIMaster.h"
#include "VisualEffectParams.h"
#include "SEffectsHolder.h"
#include "ResRef.h"
#include "GameModeDialogData.h"
#include "CutscenePlayer.h"
#include "ObjectTimer.h"
#include "LodManager.h"
#include "AnimationRequest.h"
#include "Command.h"
#include "LocString.h"
#include "Animation/AnimationManager.h"
#include "Math/Matrix4x4fArray.h"
#include "VfxManager.h"
#include "GraphicsStructures/Object.h"
#include "GdaTables.h"
#include "CAmbientDialogManager.h"
#include "FloatyLayer.h"
#include "ObjectMap.h"
#include "CGameObjectArray.h"
#include "EventListener.h"
#include "CCCreatureStats.h"
#include "SubActionPool.h"
#include "CClientOptions.h"
#include "AnimationPlacement.h"
#include "GameModeController.h"
#include "CCArea.h"
#include "CProjectile.h"
#include "ItemRepository.h"
#include "Journal.h"
#include "SpellRimSlots.h"
#include "Input.h"
#include "LookAt.h"
#include "Graphics/IAnimatable.h"
#include <math.h>
#include <stdlib.h>
#include "CameraControllerExplore.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Math/Plane.h"
#include "Math/Vector3f.h"
#include <float.h>
#include "World.h"
#include "GameModeLoadingState.h"
#include "Gff4/Field.h"
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"
#include "AnimEvent.h"
#include "CommandParameterBlock.h"
#include "WeaponSetRecord.h"
#include "CombatTreeSetRecord.h"
#include "CCItem.h"
#include "Equipment.h"
#include "StringPairEntry.h"
#include "ThreatEntry.h"
#include "GUI/GUIPaperdoll.h"

Messages::ClassInfo LoadGameMessage::s_classInfo = {-1, 0};

// The console name map erases its tree nodes out of line.
typedef WStringMap<Console::ConsoleFunc *>::Map ConsoleNameMap;

typedef ConsoleNameMap::_Mybase ConsoleNameTree;

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

static __forceinline wchar_t ConsoleCharAt(const ECBase::ECString &text, unsigned int i)
{
    unsigned int n = text.size();
    _ReadWriteBarrier();
    if (i > n)
        return 0;
    return text.c_str()[i];
}

static __forceinline const wchar_t *ConsoleText(const ECBase::ECString &text)
{
    const wchar_t *value = text.c_str();
    _ReadWriteBarrier();
    return value;
}

static __forceinline const wchar_t &CharAtSafe(const ECBase::ECString &s, unsigned int pos)
{
    if (pos <= s.length())
        return s[pos];
    return s[s.length()];
}

extern const int DAT_00B190A4;

extern const wchar_t g_consoleLineBreak[]; // "["

extern const wchar_t g_consolePromptDelim[]; // "]"

extern CVirtualMachine *g_pVirtualMachine;

static __forceinline void CallPrintAt(Console::Console *self, const ECBase::ECString &text, int row, int fromBottom,
                                      float seconds)
{
    self->PrintAt(const_cast<ECBase::ECString *>(&text), row, fromBottom, seconds);
}

namespace ECResMan
{
void __cdecl ReloadChangedResources(bool flag);

}

extern Eclipse::IGraphicsInternal *g_graphics;

extern CClientOptions *g_ClientOptions;

extern const unsigned char DAT_00B59407;

extern unsigned char g_objectGlowEnabled;

extern CRules *g_rules;

template __declspec(noinline)
WideStringStream &WideStringStream::operator<< <unsigned long>(unsigned long); // 0x00705A30

namespace
{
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

} // namespace

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Lod
{
unsigned char __cdecl IsModelLevelAtMost2(void *object);

}

extern LodManager g_lodManager;

typedef ECBase::ECList<Command *>::Cursor CommandCursor;

namespace std
{
template __declspec(noinline) void list<unsigned int>::pop_front();

} // namespace std

bool IsLogSuppressed();

namespace std
{
template __declspec(noinline) void list<SubAction *>::push_front(SubAction *const &);

template __declspec(noinline) void list<SubAction *>::push_back(SubAction *const &);

} // namespace std

void *operator new(unsigned int size);

void operator delete(void *p);

extern CClientExoApp *g_clientExoApp;

extern "C" __declspec(noalias) void __cdecl _invalid_parameter_noinfo();

extern ECBase::ECString g_emptyString;

template __declspec(noinline) __declspec(noalias) std::pair<std::list<Command *>::iterator, bool>::pair();

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetFirst(Cursor *cursor);

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetNext_0xC(Cursor *cursor);

static __forceinline Command *&ReadCurrentCommand(Core::ListQueue<Command *> &queue,
                                                  const ECBase::ECList<Command *>::Cursor *__restrict position)
{
    if (position->second)
    {
        return *position->first;
    }
    return queue.defaultValue;
}

// From src/Messaging/0x006169F0_LoadGameMessage_GetType.cpp
// FUNCTION: 0x006169F0
void *LoadGameMessage::GetType()
{
    if ((LoadGameMessage::GetType::s_guard & 1) == 0)
    {
        LoadGameMessage::GetType::s_guard = LoadGameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00616A30_LoadGameMessage_InitType.cpp
// FUNCTION: 0x00616A30
void LoadGameMessage::InitType()
{
    if ((LoadGameMessage::GetType::s_guard & 1) == 0)
    {
        LoadGameMessage::GetType::s_guard = LoadGameMessage::GetType::s_guard | 1;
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

namespace Console
{
// FUNCTION: 0x00616A90
const wchar_t *__cdecl Command_RefreshModuleResources(const wchar_t *)
{
    ECResMan::ReloadChangedResources(false);
    return L"Module Resources Refreshed";
}

} // namespace Console

// From src/Messaging/0x00616B10_LoadGameMessage_Clone.cpp
// FUNCTION: 0x00616B10
void *LoadGameMessage::Clone()
{
    return new LoadGameMessage(*this);
}

// From src/Messaging/0x00616B80_LoadGameMessage_GetName.cpp
// FUNCTION: 0x00616B80
void *LoadGameMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadGameMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void LoadGameMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LoadGameMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void LoadGameMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void LoadGameMessage::vf20(int, int, int, int)
{
}

// the exe folds this body with 0x00609010
void LoadGameMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&slot);
    input->ReadInt32(&saveKind);
}

// FUNCTION: 0x00616BF0
void CCObject::SetNameText(ECBase::ECString *text)
{
    nameAttribute.GetValueAddress()->SetText(*text);
    nameAttribute.NotifyObservers();
}

// FUNCTION: 0x00616C20
CombatTreeSetRecord CCCombatData::GetCombatTreeSetRecord()
{
    return weaponSetRecord;
}

// The weapon styles' tree and overlay names (the exe builds each with WeaponSetRecord's constructor 0x007C3410).

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

namespace Console
{
// FUNCTION: 0x00616C70
const wchar_t *__cdecl AddRecipe(const wchar_t *args)
{
    static ECBase::ECString s_result;
    ((ECBase::ECString &)s_result).Assign(L"AddRecipe [recipe ID]");
    ECBase::ECString line(args);
    int recipe = ((ECBase::ECString *)&line)->WideToLongSigned();
    if (line != (const wchar_t *)0)
    {
        CCParty *party = g_clientExoApp->GetParty();
        if (party != 0 && party->inventory != 0)
        {
            party->inventory->LearnRecipe(recipe);
            ECBase::ECString::Format(&s_result, L"Added recipe %d", recipe);
        }
    }
    return s_result.c_str();
}

} // namespace Console

// FUNCTION: 0x00616E50
ECBase::ECString Core::ListQueue<ECBase::ECString>::PopFront()
{
    if (!empty())
    {
        ECBase::ECString value = front();
        erase(begin());
        return value;
    }
    return defaultValue;
}

// Startup-constructed arrays preceding RefreshModuleResources/AddRecipe (0x00C33A9C, 0x00C33AAC;
// inits 0x00AD05C0, 0x00AD05E0, atexit 0x00AD6880, 0x00AD6890).
// FUNCTION: 0x00AD05C0 `dynamic initializer for 'DAT_00c33a9c''
// FUNCTION: 0x00AD6880 `dynamic atexit destructor for 'DAT_00c33a9c''
ECBase::ECDynArray<void *> DAT_00c33a9c(0);

// FUNCTION: 0x00AD05E0 `dynamic initializer for 'DAT_00c33aac''
// FUNCTION: 0x00AD6890 `dynamic atexit destructor for 'DAT_00c33aac''
ECBase::ECDynArray<ECBase::ECString> DAT_00c33aac(0);

// FUNCTION: 0x00AD0600 `dynamic initializer for 's_registerRefreshModuleResources''
static Console::TemplateFunctionRegistrar s_registerRefreshModuleResources(Console::Command_RefreshModuleResources,
                                                                           L"RefreshModuleResources");

// FUNCTION: 0x00AD0670 `dynamic initializer for 's_registerAddRecipe''
static Console::TemplateFunctionRegistrar s_registerAddRecipe(Console::AddRecipe, L"AddRecipe");

unsigned int LoadGameMessage::GetType::s_guard = 0;
