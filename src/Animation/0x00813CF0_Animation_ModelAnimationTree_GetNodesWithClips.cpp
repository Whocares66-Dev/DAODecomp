#include "Animation/AnimationTree.h"

namespace Animation {
class ModelAnimationTree {
public:
	int pad0[2];
	Multithreading::SynchSafePointer<AnimationTree> tree;  // +8
	unsigned char GetNodesWithClips(ECBase::ECDynArray<unsigned int>& outVector);
};
}

// FUNCTION: 0x00813CF0
unsigned char Animation::ModelAnimationTree::GetNodesWithClips(ECBase::ECDynArray<unsigned int>& outVector)
{
	return tree.Get()->GetNodesWithClips(outVector);
}
