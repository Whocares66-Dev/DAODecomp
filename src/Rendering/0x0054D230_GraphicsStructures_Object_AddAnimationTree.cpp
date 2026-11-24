#include "Animation/AnimationTree.h"  // verified class header (tools/adopt.py)
#include "Multithreading/SynchSafePointer.h"
// The exe pushes the tree through std::vector<unsigned int>::push_back out of line (0x0049D170).
template<> void std::vector<unsigned int>::push_back(const unsigned int&);

namespace GraphicsStructures { class Object; }

namespace Animation {
class ModelAnimationTree {
public:
    int pad0;
    GraphicsStructures::Object* owner;
};


}

namespace Multithreading {
}

namespace GraphicsStructures {
class Object {
public:
    virtual ~Object();
    virtual void vfunction1();
    virtual void GetAnimationTask();
    virtual void UpdateAnimationNow();
    virtual void FindNodeByName();
    virtual Animation::ModelAnimationTree* FindAnimationTree(const ECBase::ECString& name);
    virtual bool AddAnimationTree(Multithreading::SynchSafePointer<Animation::AnimationTree> animationTree);
    __forceinline bool HasTree(const wchar_t* key) { return FindAnimationTree(key) != 0; }
private:
    int pad0[(0x17c - 4) / 4];
    std::vector<unsigned int> animationTrees;
};
}

// FUNCTION: 0x0054D230
bool GraphicsStructures::Object::AddAnimationTree(Multithreading::SynchSafePointer<Animation::AnimationTree> animationTree)
{
    if (animationTree.target == 0) {
        return false;
    }
    Animation::AnimationTree* factory = (Animation::AnimationTree*)animationTree.Get();
    bool exists = HasTree((const wchar_t*)factory->unk14);
    if (!exists) {
        Animation::ModelAnimationTree* tree = (Animation::ModelAnimationTree*)factory->CreateInstance();
        tree->owner = this;
        unsigned int handle = (unsigned int)tree;
        animationTrees.push_back(handle);
    }
    return true;
}

