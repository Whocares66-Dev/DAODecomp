#include <xmmintrin.h>
#include <intrin.h>
#include "Graphics/ISceneInstance.h"
#include "Graphics/IMemoryFootprint.h"

// These recovered headers carry distinct partial container and owner definitions.
namespace AnimationDeclarations {
#include "AnimWeightRequests.h"
}
using AnimationDeclarations::AnimBase;
using AnimationDeclarations::AnimWeightRequests;
namespace ActionDeclarations {
#include "EC/Cutscene/Actor/Action.h"
}
namespace ClipDeclarations {
#include "EC/Cutscene/Actor/ClipRecord.h"
}
namespace EffectDeclarations {
#include "SEffectsHolder.h"
}
using EffectDeclarations::SEffectsHolder;

namespace AnimationDeclarations { namespace std { template<> class vector<unsigned int> {
public:
    vector(const vector&);
    unsigned size() const;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int proxy;
    unsigned* _Myfirst;
    unsigned* _Mylast;
    unsigned* _Myend;
};
} }
template<> std::vector<std::wstring>::~vector();
namespace ECBase {
template<> class ECDynArray<ActionDeclarations::EC::Cutscene::Actor::Action*> : public std::vector<ActionDeclarations::EC::Cutscene::Actor::Action*> {
public:
    void DeleteAllVirtual(unsigned char freeStorage);
};
}

class SoundEmitter {
public:
    ~SoundEmitter();
    int pad[0x60 / 4];
};

class CAppearance {
public:
    ~CAppearance();
    int pad[0x1F0 / 4];
};

namespace EC { namespace Cutscene {
class ActorMember168 {
public:
    ~ActorMember168();
    int pad[0x4C / 4];
};

} }



class PartLookAtController {
public:
    virtual ~PartLookAtController() {}
    int pad[0x44 / 4 - 1];
};

class LookAt {
public:
    char pad0[0x10];
    PartLookAtController bodyController;
    PartLookAtController headController;
    PartLookAtController eyesController;
    ~LookAt() {}
};

class BindRecord {
public:
    char pad0[0x3c];
    std::vector<std::wstring> names;
};

namespace EC { namespace Cutscene { class Actor; } }
using EC::Cutscene::Actor;

class CutscenePlayer {
public:
    char pad0[0x1c];
    Graphics::ISceneInstance* scene;
    char pad1[0x140 - 0x20];
    char blendtree[0x1d8 - 0x140];
    Actor* cameraActor;
};

class CCCreature {
public:
    virtual ~CCCreature();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void ResetVisualState();
    int pad4[(0x70-4)/4];
    __forceinline SEffectsHolder& Effects() { return *reinterpret_cast<SEffectsHolder*>(pad4 + sizeof(pad4)/sizeof(int)); }
};

class CClientExoApp {
public:
    void* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

namespace ECMemory { void __cdecl Free(void* p); }

typedef void (__thiscall *VFnV)(void*);
typedef void (__thiscall *VFnI)(void*, int);
typedef void* (__thiscall *VFnR)(void*);
typedef void (__thiscall *VFnIP)(void*, void*, int);

namespace EC {
namespace Cutscene {
class Actor {
public:
    typedef ActionDeclarations::EC::Cutscene::Actor::Action Action;
    typedef ClipDeclarations::EC::Cutscene::Actor::ClipRecord ClipRecord;
    ~Actor();
    __forceinline int GetActorId() const { return actorId; }

    void DetachCrust(int hostActorId, int crustActorId);
    void RemoveAnimation(std::wstring* treeName, std::wstring* clipName);
    CCCreature* GetMappedCreature();
    void* GetEntity();

    std::wstring name;
    int actorId;
    int room;
    bool master;
    std::wstring modelResRef;
    std::wstring mappingTag;
    char pad60[0x150 - 0x60];
    CutscenePlayer* player;
    Graphics::IBaseObject* model;
    LookAt* lookAt;
    char pad15C[0x168 - 0x15C];
    ActorMember168 member168;
    unsigned int playAnimationCount;
    bool bound;
    bool modelNotOwned;
    char pad1BA[0x1C0 - 0x1BA];
    unsigned int mappedCreatureId;
    std::wstring creatureResRef;
    AnimBase* assembledEntity;
    char pad1E4[0x1F0 - 0x1E4];
    CAppearance appearance;
    unsigned short appearanceType;
    char pad3E2[0x3F0 - 0x3E2];
    SoundEmitter soundEmitter;
    bool usesPose;
    char pad451[0x45C - 0x451];
    std::wstring treeName;
    std::wstring poseClip;
    std::wstring previousPoseClip;
    std::wstring transitionClip;
    char pad4CC[0x4F4 - 0x4CC];
    BindRecord* bindRecord;
    AnimationDeclarations::std::vector<unsigned int> crustActorIds;
    int crustTarget;
    bool crustApplied;
    char pad50D[0x518 - 0x50D];
    ECBase::ECDynArray<Action*> actions;
    std::vector<ClipRecord> clipRecords;
    std::vector<void*> blendList;
    std::vector<void*> extendedList;
};
}
}

template<> std::vector<EC::Cutscene::Actor::ClipRecord>::~vector();

// Preserve the original unchecked array access and its shared default value.
__forceinline unsigned int& CrustAt(const AnimationDeclarations::std::vector<unsigned int>& values, unsigned int i) {
    unsigned int* p = values._Myfirst;
    if (p) {
        unsigned int count = (unsigned int)(values._Mylast - p);
        p += i;
        if (i < count) return *p;
    }
    return *(unsigned int*)&ECBase::ECDynArray<int>::s_default;
}

// FUNCTION: 0x007E04E0
EC::Cutscene::Actor::~Actor()
{
    AnimationDeclarations::std::vector<unsigned int> crust(crustActorIds);
    unsigned int i = 0;
    if (crust.size() > 0) {
        do {
            DetachCrust(GetActorId(), CrustAt(crust, i));
            i = i + 1;
        } while (i < crust.size());
    }
    if (crustApplied != false && crustTarget != -1) {
        DetachCrust(crustTarget, GetActorId());
    }
    if (usesPose != false) {
        RemoveAnimation(&treeName, &poseClip);
    }
    actions.DeleteAllVirtual(0);
    LookAt* p = lookAt;
    if (p != 0) {
        delete p;
        lookAt = 0;
    }
    if (model != 0 && modelNotOwned == false) {
        Graphics::ISceneInstance* s = player->scene;
        if (s != 0) {
            s->RemoveObject(model, false);
        }
        if (model != 0) {
            delete model;
            model = 0;
        }
    }
    if (mappedCreatureId != 0xffffffff && g_clientExoApp != 0) {
        CCCreature* piVar4 = GetMappedCreature();
        if (piVar4 != 0) {
            if (modelNotOwned == false) {
                piVar4->ResetVisualState();
                delete piVar4;
                piVar4 = 0;
            }
            else {
                AnimBase* piVar5 = reinterpret_cast<AnimBase*>(piVar4->Effects().GetAnimation());
                CutscenePlayer* owner = player;
                VFnIP fn = (*(VFnIP*)((char*)*(void**)piVar5 + 0x94));
                fn(piVar5, owner->blendtree, 5);
            }
            if (appearanceType == 1000) {
                AnimBase* animation = reinterpret_cast<AnimBase*>(piVar4->Effects().GetAnimation());
                AnimWeightRequests* req = (AnimWeightRequests*)((char*)animation + 0x208);
                req->SetRequest(1, 1, 0.0f, -1.0f);
            }
        }
    }
    void* ent = GetEntity();
    if (ent != 0 && modelNotOwned == false && assembledEntity != 0) {
        assembledEntity->RemoveFromScene();
        assembledEntity->Unload();
        if (assembledEntity != 0) {
            delete assembledEntity;
            assembledEntity = 0;
        }
    }
    if (player->cameraActor == this) {
        player->cameraActor = 0;
    }
    BindRecord* br = bindRecord;
    if (br != 0) {
        delete br;
        bindRecord = 0;
    }
}
