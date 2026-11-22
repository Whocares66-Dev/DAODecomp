// Candidate for 0x00813D10 Animation::ModelAnimationTree::GetClipNames. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Animation/AnimationTree.h"  // verified class header (tools/adopt.py)
namespace Animation {
class ModelAnimationTree {
public:
	int pad0[2];
	bool GetClipNames(std::vector<unsigned int>* out);
};
}

class Stub {
public:
	Animation::AnimationTree* GetDword_0x0();
};

// FUNCTION: 0x00813D10
bool Animation::ModelAnimationTree::GetClipNames(std::vector<unsigned int>* out)
{
	Stub* s = reinterpret_cast<Stub*>(reinterpret_cast<char*>(this) + 8);
	return s->GetDword_0x0()->GetClipNames(out);
}
