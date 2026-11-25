#include "GraphicsStructures/Object.h"
#include "Animation/AnimationTree.h"
#include "Animation/ModelAnimationTree.h"

// The exe pushes the tree through std::vector<unsigned int>::push_back out of line (0x0049D170).
template<> void std::vector<Animation::ModelAnimationTree*>::push_back(Animation::ModelAnimationTree* const&);

static __forceinline bool HasAnimationTree(GraphicsStructures::Object* object, const wchar_t* name)
{
    return object->FindAnimationTree(name) != 0;
}

// FUNCTION: 0x0054D230
bool GraphicsStructures::Object::AddAnimationTree(Multithreading::SynchSafePointer<Animation::AnimationTree> animationTree)
{
    if (!animationTree.IsValid()) {
        return false;
    }
    Animation::AnimationTree* factory = animationTree.Get();
    bool exists = HasAnimationTree(this, (const wchar_t*)factory->unk14);
    if (!exists) {
        Animation::ModelAnimationTree* tree = (Animation::ModelAnimationTree*)factory->CreateInstance();
        tree->model = (int)this;
        Animation::ModelAnimationTree* added = tree;
        animationTrees.push_back(added);
    }
    return true;
}