// Candidate for 0x00813D30 Animation::ModelAnimationTree::GetNodeNames. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Stub {
public:
	int GetDword_0x0();
};

class AnimationTree {
public:
	bool GetNodeNames(void* outVector);
};

namespace Animation {
class ModelAnimationTree {
public:
	int pad0[2];
	void GetNodeNames(void* outVector);
};
}

// FUNCTION: 0x00813D30
void Animation::ModelAnimationTree::GetNodeNames(void* outVector)
{
	Stub* s = reinterpret_cast<Stub*>(reinterpret_cast<char*>(this) + 8);
	reinterpret_cast<AnimationTree*>(s->GetDword_0x0())->GetNodeNames(outVector);
}
