#include <intrin.h>
#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#include <windows.h>
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include "ECBase/ECString.h"
#include <vector>

// These headers describe different portions of the VC8 containers and nested owners.
namespace SceneContainers { using std::pair; }
#define std SceneContainers
#include "Graphics/ISceneInstance.h"
#undef std
#define std AnimationContainers
#include "AnimWeightRequests.h"
#undef std
#define std EffectContainers
#include "SEffectsHolder.h"
#undef std
// Bind uses the shared action and its vtable alongside its full actor layout.
#define Actor ActionOwner
#define Vec4 ActionVec4
#define Quaternion ActionQuaternion
#define CutscenePlayer ActionPlayer
#define ECBase ActionContainers
#include "EC/Cutscene/Actor/Action.h"
#undef ECBase
#undef CutscenePlayer
#undef Quaternion
#undef Vec4
#undef Actor
#define Actor ClipRecordTypes
#define std ClipContainers
#include "EC/Cutscene/Actor/ClipRecord.h"
#undef std
#undef Actor
namespace BindDeclarations {
#include "CutscenePlayer/BindRecord.h"
}

#include "CRules.h"

class CAppearance {
public:
    CAppearance(); ~CAppearance();
    static bool LoadFromCreatureTemplate(CAppearance* appearance, void* resref);
    unsigned GetModelKind(unsigned char original);
    void CopyFrom(CAppearance* other);
    int IsDifferentFrom(CAppearance* other);
    char pad0[0x58];
    unsigned short appearanceType, originalAppearanceType;
    char pad5C[0x1f0-0x5c];
};
namespace Graphics {
class Graphics { public:
    virtual void vf00();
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
    virtual IBaseObject* CreateModelNode(void*,void*,int,int,int);
    virtual void vf84();
    virtual IBaseObject* CreateModelNode_88(void*,void*,IBaseObject*,int,int,int);
};
}
extern Graphics::Graphics* g_graphics;
namespace GraphicsStructures {
class ILight { public: virtual void vf00(); virtual void vf04(); };
}
namespace std {
template<> class vector<GraphicsStructures::ILight*> : public SceneContainers::vector<GraphicsStructures::ILight*> {
public:
    static GraphicsStructures::ILight* s_default;
};
}
namespace SmartData { class Attribute { public: unsigned Get(); int unk0; }; }
class CCObject { public: int unk0; SmartData::Attribute objectId; };
class CCParty { public: char pad0[0x1e8]; SmartData::Attribute leader; };
class CClientExoApp { public: CCObject* GetObjectById(unsigned id); CCParty* GetParty(); };
extern CClientExoApp* g_clientExoApp;
class CCCreature { public:
    virtual void vf00();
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
    virtual void vf104(Graphics::ISceneInstance* scene);
    virtual void vf108();
    char pad4[0x70-4]; char effects[sizeof(SEffectsHolder)];
    char pad74[0x7b0-0x70-sizeof(SEffectsHolder)]; CAppearance* appearance;
    int unk7B4; CAppearance* appearanceSnapshot;
    bool SetAppearance(CAppearance* requested, bool async, bool flag, bool force);
};
namespace EC { namespace Cutscene { class Actor; } }
class Conversation;
class CutscenePlayer {
public:
    typedef BindDeclarations::CutscenePlayer::BindRecord BindRecord;
    char pad0[0x1c]; Graphics::ISceneInstance* scene;
    char pad20[0x98-0x20]; char unk98;
    char pad99[0xfc-0x99]; SceneContainers::vector<unsigned> usedObjectIds;
    char pad10C[0x11d-0x10c]; bool stageAtCurrentLocation;
    char pad11E[0x140-0x11e]; int blendtree[7];
    ECBase::ECString blendtreeName; int unk178; int henchmanCounter;
    char pad180[0x23c-0x180]; Conversation* conversation;
    unsigned ResolveTag(void* tag,int index);
    bool BindObjectToActor(int id,CCObject* object,bool putBack);
    EC::Cutscene::Actor* FindActorById(int id);
    void BindObject(CCObject* object);
};
namespace EC { namespace Cutscene {
class Actor {
public:
    typedef ActionOwner::Action Action;
    typedef ClipRecordTypes::ClipRecord ClipRecord;
    char pad0[0x1c]; int actorId; int room; bool master;
    ECBase::ECString modelResRef; ECBase::ECString mappingTag;
    char pad60[0x150-0x60]; CutscenePlayer* player; Graphics::IBaseObject* model;
    char pad158[0x1b4-0x158]; unsigned playAnimationCount;
    bool bound; char pad1b9[7]; unsigned mappedCreatureId;
    ECBase::ECString creatureResRef; AnimBase* assembledEntity;
    char pad1e4[12]; CAppearance appearance; unsigned short appearanceType;
    char pad3e2[0x4f4-0x3e2]; CutscenePlayer::BindRecord* bindRecord;
    SceneContainers::vector<unsigned> crustActorIds; int crustTarget; int unk50C;
    float modelScale; int lightSubsetCell;
    ECBase::ECDynArray<Action*> actions; SceneContainers::vector<ClipRecord> clipRecords;
    bool Bind();
    AnimBase* GetEntity(); CCCreature* GetMappedCreature();
    Graphics::IBaseObject* GetModelHandle(); std::vector<GraphicsStructures::ILight*>* GetModelComponents();
    void ClearUnmaskedSlots(CAppearance* appearance); void AddOverlayTree();
    void ForceModelLevel(AnimBase* entity); void AddAnimationTree(void* tree);
    void ApplyFollowerAniHack(); void UpdatePoseTransition();
};
} }
class AnimBaseWield;
bool EquipWeaponModel(unsigned char slot, CAppearance* app, AnimBaseWield* wield, volatile unsigned id);
bool BuildAppearanceModel(CAppearance* appearance, AnimBase* entity,bool mode,unsigned id);

__forceinline bool IsPartyLeader(CCObject* object)
{
    CCParty* party = g_clientExoApp->GetParty();
    unsigned leader = party->leader.Get();
    return leader == object->objectId.Get();
}
template<class T> __forceinline T& ComponentAt(std::vector<T>& v, unsigned i) { if (i < v.size()) return v[i]; return std::vector<T>::s_default; }
// FUNCTION: 0x007E36B0
bool EC::Cutscene::Actor::Bind()
{
    if (bound) return false;
    if (!model) {
        if (mappedCreatureId == ~0u && !assembledEntity && mappingTag.size()) {
            unsigned id;
            unsigned resolvedId;
            ECBase::ECString* tag = &mappingTag;
            if (!tag->StartsWith(L"HENCHMAN", 8)) {
                resolvedId = player->ResolveTag(tag, 0);
                id = resolvedId;
            } else {
                do {
                    ++player->henchmanCounter;
                    resolvedId = player->ResolveTag(tag,player->henchmanCounter);
                    id = resolvedId;
                    if (resolvedId == ~0u) goto create_model;
                } while (((Core::Vector*)&player->usedObjectIds)->VectorContains(id));
            }
            if (resolvedId != ~0u && g_clientExoApp && !((Core::Vector*)&player->usedObjectIds)->VectorContains(id)) {
                CCObject* object = g_clientExoApp->GetObjectById(resolvedId);
                if (object) {
                    bool putBack;
                    if (!player->conversation || (player->stageAtCurrentLocation &&
                        IsPartyLeader(object))) putBack = true;
                    else putBack = false;
                    player->BindObjectToActor(actorId,object,putBack);
                    SceneContainers::vector<unsigned>* used = &player->usedObjectIds;
                    used->push_back(id);
                }
            }
        }
create_model:
        if (!model && mappedCreatureId == ~0u && !assembledEntity) {
            if (modelResRef.size()) {
                if (crustTarget == -1) model = g_graphics->CreateModelNode(&modelResRef,&modelResRef,-1,-1,0);
                else {
                    Actor* target = player->FindActorById(crustTarget);
                    if (target) {
                        Graphics::IBaseObject* handle = target->GetModelHandle();
                        model = g_graphics->CreateModelNode_88(&modelResRef,&modelResRef,handle,-1,-1,0);
                    }
                }
            } else if (creatureResRef.size()) {
                CAppearance* app = &appearance;
                CAppearance::LoadFromCreatureTemplate(app,&creatureResRef);
                ClearUnmaskedSlots(app);
                assembledEntity = AnimBase::Create(app->GetModelKind(0));
                if (assembledEntity) {
                    assembledEntity->LodLevelFromBand(0,0);
                    unsigned objectId = mappedCreatureId;
                    BuildAppearanceModel(app, assembledEntity, false, objectId);
                    unsigned char slot = 3;
                    do {
                        EquipWeaponModel(slot, app, (AnimBaseWield*)assembledEntity, ~0u);
                        ++slot;
                    } while (slot < 5);
                    unsigned type = appearance.appearanceType;
                    appearanceType = (unsigned short)type;
                    AddOverlayTree();
                }
            }
        }
    }
    AnimBase* entity = GetEntity();
    if (entity) ForceModelLevel(entity);
    if (g_clientExoApp && bindRecord) {
        CCObject* object;
        if (mappedCreatureId != ~0u) object = g_clientExoApp->GetObjectById(mappedCreatureId);
        else object = g_clientExoApp->GetObjectById(bindRecord->objectId);
        if (object) player->BindObject(object);
    }
    if (model || mappedCreatureId != ~0u || assembledEntity) AddAnimationTree(&player->blendtree);
    for (unsigned i=0; i<actions.size(); ++i) actions.At(i)->OnBind();
    if (g_clientExoApp && player->scene && (!bindRecord || player->unk98 == 1)) {
        CCCreature* creature = GetMappedCreature();
        if (creature) { creature->vf108(); Graphics::ISceneInstance* scene = player->scene; creature->vf104(scene); }
        else if (model) { Graphics::ISceneInstance* scene = player->scene; scene->AddObject(model,true); }
        else if (assembledEntity) { Graphics::ISceneInstance* scene = player->scene; assembledEntity->AddToScene(scene); }
    }
    if (GetModelHandle()) {
        GetModelHandle()->vf154();
        if (modelScale != 1.0f) GetModelHandle()->SetUniformScale(modelScale);
    }
    std::vector<GraphicsStructures::ILight*>* components = GetModelComponents();
    if (components) {
        unsigned count = components->size();
        for (unsigned i=0; i<count; ++i) {
            ComponentAt(*components, i)->vf04();
        }
    }
    ((Core::Vector*)&clipRecords)->VectorReserveIfLarger<ClipRecord>(playAnimationCount);
    if (mappedCreatureId != ~0u && g_clientExoApp) {
        CCCreature* creature = GetMappedCreature();
        if (creature) {
            __declspec(align(16)) CAppearance app;
            CAppearance* snapshot = creature->appearanceSnapshot;
            app.CopyFrom(snapshot);
            ClearUnmaskedSlots(&app);
            CAppearance* current = creature->appearance;
            if (app.IsDifferentFrom(current)) {
                creature->SetAppearance(&app, false, false, false);
            }
            CAppearance* applied = creature->appearance;
            unsigned activeType = applied->appearanceType;
            appearanceType = (unsigned short)activeType;
            reinterpret_cast<AnimBase*>(reinterpret_cast<SEffectsHolder*>(creature->effects)->GetAnimation())->SetBlendTreePriority(&player->blendtreeName,0);
            if (appearanceType == 1000) {
                AnimBase* animation = reinterpret_cast<AnimBase*>(reinterpret_cast<SEffectsHolder*>(creature->effects)->GetAnimation());
                float weight = CRules::GetGlobalFloat(0x17,0x3fc13de1,0.30000001192092896f);
                ((AnimWeightRequests*)((char*)animation + 0x208))->SetRequest(1,1,weight,-1.0f);
            }
        }
    }
    ApplyFollowerAniHack();
    UpdatePoseTransition();
    bound = true;
    return true;
}
