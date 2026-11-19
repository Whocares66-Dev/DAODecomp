// Candidate for 0x00813CF0 Animation::ModelAnimationTree::GetNodesWithClips. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Stub {
public:
	void* GetDword_0x0();
};

namespace Animation {
class AnimationTree {
public:
	unsigned char GetNodesWithClips(void* outVector);
};

class ModelAnimationTree {
public:
	int pad0[2];
	unsigned char GetNodesWithClips(void* outVector);
};
}

// FUNCTION: 0x00813CF0
unsigned char Animation::ModelAnimationTree::GetNodesWithClips(void* outVector)
{
	Stub* s = reinterpret_cast<Stub*>(reinterpret_cast<char*>(this) + 8);
	return reinterpret_cast<Animation::AnimationTree*>(s->GetDword_0x0())->GetNodesWithClips(outVector);
}
