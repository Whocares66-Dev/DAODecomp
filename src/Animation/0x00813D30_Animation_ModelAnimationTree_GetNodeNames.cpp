// Candidate for 0x00813D30 Animation::ModelAnimationTree::GetNodeNames. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Animation/ModelAnimationTree.h"
#include "Stub.h"

class AnimationTree {
public:
	bool GetNodeNames(void* outVector);
};



// FUNCTION: 0x00813D30
void Animation::ModelAnimationTree::GetNodeNames(void* outVector)
{
	Stub* s = reinterpret_cast<Stub*>(reinterpret_cast<char*>(this) + 8);
	reinterpret_cast<AnimationTree*>(s->GetDword_0x0())->GetNodeNames(outVector);
}
