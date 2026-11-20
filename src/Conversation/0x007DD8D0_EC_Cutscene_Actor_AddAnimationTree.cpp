// Candidate for 0x007DD8D0 EC::Cutscene::Actor::AddAnimationTree.

class CClientExoApp {
public:
    void* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class AnimTree;
class AnimTreeBase;

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    ~SynchSafePointer() throw() { Release(); }
    SynchSafePointer(const SynchSafePointer& o);
    template<class U> SynchSafePointer(const SynchSafePointer<U>& o);
    void Release();
    T* target;
    int unk;
};
}

struct TreeRef {
    TreeRef(const Multithreading::SynchSafePointer<AnimTree>& s) : p(s) {}
    Multithreading::SynchSafePointer<AnimTree> p;
};

namespace Animation {
class AnimationManager {
public:
    static AnimationManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual Multithreading::SynchSafePointer<AnimTree> GetTree(void* name);
};
}

class ModelPart {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(TreeRef t);
};

class ModelHandle {
public:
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
    virtual ModelPart* GetPart();
};

class AnimBase {
public:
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
    virtual void AddTree(void* animName, int flags);
};

class CreatureSub {
public:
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
    virtual AnimBase* GetBase();
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void AddAnimationTree(void* animName);
    void* GetMappedCreature();

    int pad0[0x154 / 4];
    ModelHandle* model;
    int pad1[(0x1C0 - 0x158) / 4];
    unsigned int mappedCreatureId;
    int pad2[(0x1E0 - 0x1C4) / 4];
    AnimBase* assembledEntity;
};
}
}

static __forceinline void ApplyTree(ModelPart* p, Multithreading::SynchSafePointer<AnimTree>& t)
{
    p->vf18(t);
}

static __forceinline Multithreading::SynchSafePointer<AnimTreeBase> AsBase(const Multithreading::SynchSafePointer<AnimTree>& t)
{
    return t;
}

// FUNCTION: 0x007DD8D0
void EC::Cutscene::Actor::AddAnimationTree(void* animName)
{
    if (model != 0) {
        Animation::AnimationManager* mgr = Animation::AnimationManager::Get();
        Multithreading::SynchSafePointer<AnimTree> tree =mgr->GetTree(animName);
        if (tree.target != 0) {
            model->GetPart()->vf18(tree);
        }
        return;
    }
    if (mappedCreatureId != 0xffffffff) {
        if (g_clientExoApp != 0) {
            void* creature = GetMappedCreature();
            if (creature != 0) {
                AnimBase* base = ((CreatureSub*)((char*)creature + 0x70))->GetBase();
                base->AddTree(animName, 5);
            }
        }
    }
    else if (assembledEntity != 0) {
        assembledEntity->AddTree(animName, 5);
    }
}
