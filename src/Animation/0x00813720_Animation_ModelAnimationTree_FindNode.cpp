// Candidate for 0x00813720 Animation::ModelAnimationTree::FindNode. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Stub {
public:
	int GetDword_0x0();
};

namespace Animation {
class ModelAnimationTree {
public:
	int pad0[2];
	int FindEntryIndex(const void* nameKey);
	int FindNode(const void* nameKey);
};
}

// FUNCTION: 0x00813720
int Animation::ModelAnimationTree::FindNode(const void* nameKey)
{
	Stub* s = reinterpret_cast<Stub*>(reinterpret_cast<char*>(this) + 8);
	return reinterpret_cast<ModelAnimationTree*>(s->GetDword_0x0())->FindEntryIndex(nameKey);
}
