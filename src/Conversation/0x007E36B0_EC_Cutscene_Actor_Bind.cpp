extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    vector(unsigned int n);
    void _Tidy() throw();
    int _Pad0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    void resize(unsigned int n);
    void push_back(const T& value);
    static T s_default;
    __forceinline unsigned size() const { return _Myfirst == 0 ? 0 : (unsigned)(_Mylast - _Myfirst); }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return _Myfirst[i]; }
    ~vector() { _Tidy(); }
};
}

class AnimBase {
public:
    virtual ~AnimBase();
    virtual void AddToScene(void* scene);
    virtual void RemoveFromScene();
    virtual bool SetHeraldryMap(unsigned char index, void* texture);
    virtual bool SetTintMask(void* meshName, void* texture);
    virtual bool ApplyMaterialOverrides(void* overrides);
    virtual bool AddModelByName(void* name, int flag);
    virtual void Unload();
    virtual void SetOpacity(float a, int b);
    virtual void SetTintColor();
    virtual void SetColorAlpha(float a);
    virtual void SetColor(void* vec4);
    virtual void ForwardModel134(int arg);
    virtual unsigned int GetModelStateBits();
    virtual void SetFlaggedMeshValue();
    virtual void ForwardModel37(unsigned param_1);
    virtual void UpdateModelLoads();
    virtual void LodLevelFromBand(int level, int flag);
    virtual void ReleaseModelLod();
    virtual void SetModelFlags();
    virtual void ClearModelFlags();
    virtual bool SetWeaponTrailsEnabled(bool enabled);
    virtual bool PlayAnimationById(unsigned int animId, float speed, float startOffset, float weight, float blend, void* treeName, bool startRootMotion);
    virtual bool PlayAnimationByName(void* name, void* treeName, float speed, float startOffset, float weight, float blend);
    virtual bool StopAnimationById(int id);
    virtual bool StopAnimation(void* clip, void* tree);
    virtual void StopAll();
    virtual bool ForwardClipGroup40(void* clips, float a, float b);
    virtual bool StopClipGroup(void* clips);
    virtual bool SetSpeed(void* name, float rate, void* treeName);
    virtual bool SetAnimationTime(void* clip, float t, void* tree, int flag);
    virtual void ForwardAnimatable30(int arg);
    virtual void SetModelVisibleFlag();
    virtual bool SetBlendCurve(void* name, void* curve, bool fadeIn, void* treeName);
    virtual bool SetWeight(void* name, float weight, float blend, void* treeName);
    static AnimBase* Create(int type);
    void SetBlendTreePriority(void* treeName, int position);
    bool SetWeightById(unsigned int animId, float weight, float blendTime, void* extra);
};

class AnimBase;

class AnimWeightRequests {
public:
    struct Request { float weight; int kind; };
    static Request s_defaultRequest;
    __forceinline unsigned Size() { return requests._Myfirst ? (unsigned)(requests._Mylast-requests._Myfirst) : 0; }
    __forceinline Request& Get(std::vector<Request>* v, unsigned i) { if (i < v->size()) return (*v)[i]; return s_defaultRequest; }
    void Apply(float blendTime);
    ~AnimWeightRequests();
    AnimWeightRequests(AnimBase* owner, unsigned int animId);
    void SetRequest(unsigned int slot, int mode, float weight, float blendTime);
    AnimBase* owner;  // +0x0 own, 1 files; also: ? owner (own, 2 files)
    unsigned int animId;  // +0x4 own, 3 files
    std::vector<Request> requests;  // +0x8 own, 2 files; also: std::vector<Request> requests (own, 1 files), std::vector<AnimWeightRequests::Request> requests (structs.csv, 1 files); overlapped by weaker: bool started +0x9
    bool started;  // +0x18 own, 2 files
    char pad_0019[0xF];  // +0x19 to the end, unproven
};

#include "CRules.h"

namespace ECBase {
class ECString {
public:
    int unk0; wchar_t buffer[8]; unsigned size; unsigned capacity;
    bool StartsWith(wchar_t* text, unsigned count);
};
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline unsigned Count() const { return this->size(); }
    __forceinline T& At(unsigned i) {
        if (i < Count()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}
class Core {
public:
    template<class T> bool VectorContains(const T& value);
    template<class T> void VectorReserveIfLarger(unsigned count);
};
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
class ISceneInstance;
class IBaseObject { public:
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
    virtual void SetUniformScale(float scale);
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
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
};
class ISceneInstance { public: void AddObject(IBaseObject* object, bool flag); };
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
namespace SmartData { class Attribute { public: unsigned Get(); int unk0; }; }
class CCObject { public: int unk0; SmartData::Attribute objectId; };
class CCParty { public: char pad0[0x1e8]; SmartData::Attribute leader; };
class CClientExoApp { public: CCObject* GetObjectById(unsigned id); CCParty* GetParty(); };
extern CClientExoApp* g_clientExoApp;
class SEffectsHolder { public:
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
    virtual AnimBase* GetAnimation();
};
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
    char pad4[0x70-4]; SEffectsHolder effects;
    char pad74[0x7b0-0x74]; CAppearance* appearance;
    int unk7B4; CAppearance* appearanceSnapshot;
    bool SetAppearance(CAppearance* requested, bool async, bool flag, bool force);
};
namespace EC { namespace Cutscene { class Actor; } }
class Conversation;
class CutscenePlayer {
public:
    struct BindRecord { unsigned objectId; };
    char pad0[0x1c]; Graphics::ISceneInstance* scene;
    char pad20[0x98-0x20]; char unk98;
    char pad99[0xfc-0x99]; std::vector<unsigned> usedObjectIds;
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
    class Action { public:
        virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
        virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
        virtual void OnBind();
    };
    class ClipRecord { public: int data[17]; };
    char pad0[0x1c]; int actorId; int room; bool master;
    ECBase::ECString modelResRef; ECBase::ECString mappingTag;
    char pad60[0x150-0x60]; CutscenePlayer* player; Graphics::IBaseObject* model;
    char pad158[0x1b4-0x158]; unsigned playAnimationCount;
    bool bound; char pad1b9[7]; unsigned mappedCreatureId;
    ECBase::ECString creatureResRef; AnimBase* assembledEntity;
    char pad1e4[12]; CAppearance appearance; unsigned short appearanceType;
    char pad3e2[0x4f4-0x3e2]; CutscenePlayer::BindRecord* bindRecord;
    std::vector<unsigned> crustActorIds; int crustTarget; int unk50C;
    float modelScale; int lightSubsetCell;
    ECBase::ECDynArray<Action*> actions; std::vector<ClipRecord> clipRecords;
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
        if (mappedCreatureId == ~0u && !assembledEntity && mappingTag.size) {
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
                } while (((Core*)&player->usedObjectIds)->VectorContains(id));
            }
            if (resolvedId != ~0u && g_clientExoApp && !((Core*)&player->usedObjectIds)->VectorContains(id)) {
                CCObject* object = g_clientExoApp->GetObjectById(resolvedId);
                if (object) {
                    bool putBack;
                    if (!player->conversation || (player->stageAtCurrentLocation &&
                        IsPartyLeader(object))) putBack = true;
                    else putBack = false;
                    player->BindObjectToActor(actorId,object,putBack);
                    std::vector<unsigned>* used = &player->usedObjectIds;
                    used->push_back(id);
                }
            }
        }
create_model:
        if (!model && mappedCreatureId == ~0u && !assembledEntity) {
            if (modelResRef.size) {
                if (crustTarget == -1) model = g_graphics->CreateModelNode(&modelResRef,&modelResRef,-1,-1,0);
                else {
                    Actor* target = player->FindActorById(crustTarget);
                    if (target) {
                        Graphics::IBaseObject* handle = target->GetModelHandle();
                        model = g_graphics->CreateModelNode_88(&modelResRef,&modelResRef,handle,-1,-1,0);
                    }
                }
            } else if (creatureResRef.size) {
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
    for (unsigned i=0; i<actions.Count(); ++i) actions.At(i)->OnBind();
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
    ((Core*)&clipRecords)->VectorReserveIfLarger<ClipRecord>(playAnimationCount);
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
            creature->effects.GetAnimation()->SetBlendTreePriority(&player->blendtreeName,0);
            if (appearanceType == 1000) {
                AnimBase* animation = creature->effects.GetAnimation();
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
