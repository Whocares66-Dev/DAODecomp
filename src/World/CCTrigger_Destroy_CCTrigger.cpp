// The original translation unit of the object 0x0079ADD0..0x0079AF50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define FADE_MAX(x) ((x) > 0.0f ? (x) : 0.0f)
#define FADE_MIN(x) ((x) < 1.0f ? (x) : 1.0f)
#include "CCTriggerAreaTransition.h"
#include "CCTriggerAudioMusicVolume.h"
#include "CCTriggerAudioVolume.h"
#include "CCTriggerTrap.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "CCTrigger.h"
#include "Gff4/RootedFile.h"
#include "Gff4/BlockRef.h"
#include <math.h>
#include <xmmintrin.h>
#include <string>
#include <vector>
#include "CCObject.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "ObjectTimer.h"
#include "Clock.h"
#include "ResRef.h"
#include "CResRef.h"
#include "CResGFF.h"
#include "CExoGFF.h"
#include "Gff4/Template.h"

__forceinline float Abs(float v)
{
    return (float)fabs(v);
}

namespace SaveSchema
{
void __cdecl AddObjectEventScriptField(void *builder, void *arg);

void __cdecl AddCommandListAndActionQueueFields(Gff4::Template *builder, void *arg);

} // namespace SaveSchema

extern const unsigned char DAT_00B593FE;

// The default arguments are distinct temporaries with their own lifetimes (Load
// 0x0079A1D0).

// By-value construction preserves the temporary and its cleanup at the
// assignment.

#include "CCCombatData.h"
#include "AnimationEvent.h"
#include "CCPlaceable.h"
#include "ItemMove.h"
#include "CCAreaOfEffectObject.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include "CGameObject.h"
#include "AnimBase.h"
#include "EffectsHolder.h"
#include "Math/Vector3.h"
#include "AnimModelLods.h"
#include "Graphics/IBaseObject.h"
#include "CRoom.h"
#include "CGameEffect.h"
#include "EffectList.h"
#include "Gff4/StructReader.h"
#include "Quaternion.h"
#include "ECBase/ECDynArray.h"
#include "CRules.h"
#include <dao_x87.h>
#include "Gff4/TypeWord.h"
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
#include "GameModeDialogData.h"
#include "LodManager.h"
#include "AnimationRequest.h"
#include "Command.h"
#include "CVirtualMachine.h"
#include "LocString.h"
#include "Animation/AnimationManager.h"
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
#include "CCParty.h"
#include "AnimationPlacement.h"
#include "GameModeController.h"
#include "CProjectile.h"
#include "ItemRepository.h"
#include "Journal.h"
#include "SpellRimSlots.h"
#include "Input.h"
#include "LookAt.h"
#include "Graphics/IAnimatable.h"
#include <stdlib.h>
#include "CameraControllerExplore.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Math/Plane.h"
#include <float.h>

extern Eclipse::IGraphicsInternal *g_graphics;

extern CClientOptions *g_ClientOptions;

extern const unsigned char DAT_00B59407;

extern unsigned char g_objectGlowEnabled;

extern CRules *g_rules;

#include "World.h"
#include "WideStringStream.h"
#include "GameModeLoadingState.h"
#include "Gff4/Field.h"
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"
#include "AnimEvent.h"
#include "CommandParameterBlock.h"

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
template __declspec(noinline) list<unsigned int>::size_type list<unsigned int>::size() const;

template __declspec(noinline) void list<unsigned int>::pop_front();

} // namespace std

class Commands
{
  public:
    int Start(void *a, void *b); // 0x0064A500
    void End(int a);             // 0x0064A510
};

bool IsLogSuppressed();

namespace std
{
template __declspec(noinline) void list<SubAction *>::push_front(SubAction *const &);

template __declspec(noinline) void list<SubAction *>::push_back(SubAction *const &);

} // namespace std

void *operator new(unsigned int size);

void operator delete(void *p);

extern CClientExoApp *g_clientExoApp;

extern CVirtualMachine *g_pVirtualMachine;

extern "C" __declspec(noalias) void __cdecl _invalid_parameter_noinfo();

extern ECBase::ECString g_emptyString;

template __declspec(noinline) __declspec(noalias) std::pair<std::list<Command *>::iterator, bool>::pair();

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetFirst(Cursor *cursor);

template <> __declspec(noalias) Command **ECBase::ECList<Command *>::GetNext_0xC(Cursor *cursor);

template __declspec(noinline) std::list<Command *>::size_type std::list<Command *>::size() const;

static __forceinline Command *&ReadCurrentCommand(Core::ListQueue<Command *> &queue,
                                                  const ECBase::ECList<Command *>::Cursor *__restrict position)
{
    if (position->second)
    {
        return *position->first;
    }
    return queue.defaultValue;
}

// FUNCTION: 0x0079ADD0
CCTrigger::~CCTrigger()
{
    g_clientExoApp->aiMaster->ClearAILevel(this);
    CCModule *m = g_clientExoApp->GetModule();
    if (m != 0)
    {
        m->RemoveNamedSlot(&this->tagText, CGameObject_data.Get());
    }
    if (this->GetArea() != 0)
    {
        this->RemoveFromArea();
    }
    CCObject::ReleaseAnimation();
    if (this->points != 0)
    {
        ::operator delete(this->points);
        this->points = 0;
    }
    if (this->outlineIndices != 0)
    {
        ::operator delete(this->outlineIndices);
        this->outlineIndices = 0;
    }
    g_clientExoApp->aiMaster->ClearAILevel(this);
}

// FUNCTION: 0x0079AF20
int CCTrigger::GetDataClass()
{
    return s_saveTemplate;
}

// FUNCTION: 0x0079AF30
CCObject *CCObject::AsObject()
{
    return this;
}

// ICF-folded with CCItem::ReleaseAnimation (0x00752B80)
void CCObject::ReleaseAnimation()
{
    AnimBase *anim = (AnimBase *)GetAnimation();
    if (anim != 0)
    {
        anim->Unload();
    }
}
