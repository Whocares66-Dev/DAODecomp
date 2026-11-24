#include "Animation/AnimationTree.h"

namespace Animation {
class ModelAnimationTree {
public:
	int pad0[2];
	Multithreading::SynchSafePointer<AnimationTree> tree;  // +8
	bool GetClipNames(ECBase::ECDynArray<unsigned int>* out);
};
}

// FUNCTION: 0x00813D10
bool Animation::ModelAnimationTree::GetClipNames(ECBase::ECDynArray<unsigned int>* out)
{
	return tree.Get()->GetClipNames(out);
}
