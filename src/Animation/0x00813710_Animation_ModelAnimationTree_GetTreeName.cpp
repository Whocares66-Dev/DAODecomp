// Candidate for 0x00813710 Animation::ModelAnimationTree::GetTreeName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Stub {
public:
	int GetDword_0x0();
};

namespace Animation {
class ModelAnimationTree {
public:
	int pad0[2];
	int GetTreeName();
};
}

// FUNCTION: 0x00813710
int Animation::ModelAnimationTree::GetTreeName()
{
	Stub* s = reinterpret_cast<Stub*>(reinterpret_cast<char*>(this) + 8);
	int p = s->GetDword_0x0();
	return *(int*)(p + 0x14);
}
