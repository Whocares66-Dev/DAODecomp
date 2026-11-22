#include <new>
#include <ResourceHandle.h>
namespace Multithreading
{
template <class T> class SynchSafePointer
{
  public:
    bool operator==(const SynchSafePointer&) const;
};
} // namespace Multithreading
class CCCreature;
class CAppearance;
class CCCreatureStats;
class AnimBase;
namespace SmartData
{
class Attribute
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void Set(CCCreature*);
    int Get();
};
} // namespace SmartData
class CCCreatureStats
{
  public:
    int GetClass();
    int GetBackground();
};
class MovementController
{
  public:
    void SetAppearanceType(unsigned short, unsigned char);
};
class ScriptVariableTable
{
  public:
    void ForScript_SetLocalInt(const void*, int, int, bool);
};
class CAppearance
{
  public:
    char pad0[0x50];
    char unk50;
    char pad51[3];
    int unk54;
    unsigned short appearanceType;
    char pad5a[0x1e4 - 0x5a];
    ResourceHandle handle;
    unsigned int GetModelKind(unsigned char);
};
class AnimBase
{
  public:
    void* GetClipRootTreeName(int);
    void SetBlendTreePriority(void*, int);
};
class AnimHolder
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual AnimBase* GetAnim();
};
class CCObject
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void SetFade(int, float, float, int);
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void SetScene(void*);
    virtual void ResetSomething();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void SetTag(void*);
    bool CreateAnimBase(int);
    void ResetFade();
    void* GetModelObject();
};
class CCCreature : public CCObject
{
  public:
    char pad4[0x70 - 4];
    AnimHolder anim;
    char pad74[0x2e0 - 0x74];
    ScriptVariableTable script;
    char pad2e1[0x7b0 - 0x2e1];
    CAppearance* appearance;
    char pad7b4[0x7c4 - 0x7b4];
    SmartData::Attribute stats;
    char pad7c8[0xa30 - 0x7c8];
    MovementController movement;
    char pada31[0xd20 - 0xa31];
    CCCreature(int, int, int);
    unsigned char GetGender();
    bool SetAppearance(CAppearance*, bool, bool, bool);
};
class Model
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual Multithreading::SynchSafePointer<int>& GetHandle();
};
class ModelPart
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void SetTransform(void*);
    virtual void p6();
    virtual void SetPosition(void*);
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void Clear();
};
class PhysicsPart
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void SetScene(void*);
};
struct ModelObject
{
    Model model;
    int unk4;
    ModelPart part;
    PhysicsPart physics;
};
namespace Graphics
{
class ISceneInstance
{
  public:
    void* GetPhysicsScene(int);
};
} // namespace Graphics
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    int pad;
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline unsigned int size() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    T& checked(unsigned int i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    T& operator[](unsigned int i)
    {
        if (i < size())
            return checked(i);
        return s_default;
    }
};
} // namespace ECBase
template <class K, class V> class Map
{
  public:
    __declspec(noalias) V* GetOrDefault(K*);
};
extern ECBase::ECDynArray<CCCreature*> g_paperdollCreatures;
extern Map<unsigned int, ResourceHandle> g_paperdollHeadMorphByCreature;
extern int g_paperCreatureTag;
namespace GUI
{
class GUIPaperdoll
{
  public:
    char pad0[0x58];
    CCCreature* creature;
    SmartData::Attribute attr;
    char pad60[0x6c - 0x60];
    bool flag6c;
    char pad6d[0x84 - 0x6d];
    Graphics::ISceneInstance* scene;
    char pad88[0x120 - 0x88];
    int unk120[4];
    int unk130[4];
    int unk140;
    char pad144[0x318 - 0x144];
    int unk318;
    void ResetMorphEditor();
    void RemovePaperCreature();
    void RefreshPaperCreature(CAppearance*);
    void UpdateCamera(int);
    void LoadHeadPreset(float, bool, bool);
    void SetCreature(CCCreature*, bool, bool, int);
};
} // namespace GUI
__forceinline SmartData::Attribute* GetCreatureStats(CCCreature* creature)
{
    return &creature->stats;
}
// FUNCTION: 0x007BC110
void GUI::GUIPaperdoll::SetCreature(CCCreature* const source, bool loadHeadPreset, bool useCachedCreature,
                                    int arg)
{
    ResetMorphEditor();
    creature = source;
    if (source && scene)
    {
        if (useCachedCreature)
        {
            flag6c = false;
            bool alreadySelected = false;
            if (arg == 0 && unk318 == 3)
                (volatile int&)arg = 3;
            unk318 = arg;
            for (unsigned int i = 0; i < g_paperdollCreatures.size(); ++i)
            {
                if (g_paperdollCreatures[i]->appearance->unk50 != source->appearance->unk50)
                    continue;
                if (g_paperdollCreatures[i]->appearance->unk54 != source->appearance->unk54)
                    continue;
                if (arg >= 3)
                {
                    CCCreatureStats* cachedStats =
                        (CCCreatureStats*)GetCreatureStats(g_paperdollCreatures[i])->Get();
                    CCCreatureStats* sourceStats = (CCCreatureStats*)source->stats.Get();
                    if (cachedStats->GetClass() != sourceStats->GetClass())
                        continue;
                    cachedStats = (CCCreatureStats*)GetCreatureStats(g_paperdollCreatures[i])->Get();
                    sourceStats = (CCCreatureStats*)source->stats.Get();
                    if (cachedStats->GetBackground() != sourceStats->GetBackground())
                        continue;
                }
                if ((CCCreature*)attr.Get() == g_paperdollCreatures[i])
                    alreadySelected = true;
                else
                {
                    RemovePaperCreature();
                    attr.Set(g_paperdollCreatures[i]);
                }
                void* obj = ((CCCreature*)attr.Get())->GetModelObject();
                ModelObject* model = obj ? (ModelObject*)((char*)obj - 8) : 0;
                arg = attr.Get();
                if (!(*(Multithreading::SynchSafePointer<int>*)g_paperdollHeadMorphByCreature.GetOrDefault(
                          (unsigned int*)&arg) == model->model.GetHandle()))
                {
                    ((CCCreature*)attr.Get())->ResetSomething();
                    model->part.Clear();
                    arg = attr.Get();
                    CAppearance* appearance = ((CCCreature*)attr.Get())->appearance;
                    appearance->handle = *g_paperdollHeadMorphByCreature.GetOrDefault((unsigned int*)&arg);
                    ((CCCreature*)attr.Get())
                        ->SetAppearance(((CCCreature*)attr.Get())->appearance, false, false, false);
                }
                else if (alreadySelected)
                    return;
                obj = ((CCCreature*)attr.Get())->GetModelObject();
                model = obj ? (ModelObject*)((char*)obj - 8) : 0;
                model->physics.SetScene(scene->GetPhysicsScene(0));
                ((CCCreature*)attr.Get())->ResetFade();
                ((CCCreature*)attr.Get())->SetScene(scene);
                goto finish;
            }
            goto remove;
        }
        else
        {
            flag6c = true;
            unk318 = arg;
            RemovePaperCreature();
            attr.Set(new CCCreature(-1, 0, 1));
            CCCreature* src = creature;
            arg = src->appearance->appearanceType;
            CCCreature* target = (CCCreature*)attr.Get();
            MovementController* movement = &target->movement;
            movement->SetAppearanceType((unsigned short)arg, src->GetGender());
            unsigned int kind = creature->appearance->GetModelKind(0);
            ((CCCreature*)attr.Get())->CreateAnimBase(kind);
            struct
            {
                int a;
                int b;
            } key = {0, 11};
            ((CCCreature*)attr.Get())->script.ForScript_SetLocalInt(&key, 1, 1, true);
            RefreshPaperCreature(0);
        }
    finish:
        ((CCCreature*)attr.Get())->SetTag(&g_paperCreatureTag);
        void* name = ((CCCreature*)attr.Get())->anim.GetAnim()->GetClipRootTreeName(1);
        if (name)
            ((CCCreature*)attr.Get())->anim.GetAnim()->SetBlendTreePriority(name, 0);
        ((CCCreature*)attr.Get())->SetFade(1, 1.0f, -1.0f, 1);
        if (unk140 == 1)
        {
            void* o = ((CCCreature*)attr.Get())->GetModelObject();
            ModelObject* m = o ? (ModelObject*)((char*)o - 8) : 0;
            m->part.SetTransform(unk130);
            m->part.SetPosition(unk120);
        }
        UpdateCamera(0);
        if (!useCachedCreature && loadHeadPreset)
            LoadHeadPreset(0.0f, true, false);
        return;
    }
remove:
    RemovePaperCreature();
}
