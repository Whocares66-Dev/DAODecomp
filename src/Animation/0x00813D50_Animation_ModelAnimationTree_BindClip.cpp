// Candidate for 0x00813D50 Animation::ModelAnimationTree::BindClip.

#include "Stub.h"

class ModelAnimation {
public:
	void BindTracks(void* bones, void* outTracks);
};

namespace Animation {
class ModelAnimationTree {
public:
	bool BindClip(void* clipHandle, void* nodes, void* out);
};
}

// FUNCTION: 0x00813D50
bool Animation::ModelAnimationTree::BindClip(void* clipHandle, void* nodes, void* out)
{
	reinterpret_cast<ModelAnimation*>(reinterpret_cast<Stub*>(clipHandle)->GetDword_0x0())->BindTracks(nodes, out);
	return true;
}
