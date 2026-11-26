namespace Stub {
int GetDword_0x0();
}

namespace Animation {
class ModelAnimation {
public:
	void Load();
	int pad0[2];
	float clipLength;
};

class ModelAnimationTree {
public:
	class Entry {
	public:
		Entry(bool exposed, float weight);
		Entry(const Entry& o);
		~Entry();
		float GetClipLength();
		int pad0[13];
	};
};
}

using namespace Animation;

// FUNCTION: 0x00811CE0
float ModelAnimationTree::Entry::GetClipLength()
{
	float result = -1.0f;
	if (pad0[0] != 0) {
		ModelAnimation* anim = (ModelAnimation*)Stub::GetDword_0x0();
		anim->Load();
		result = anim->clipLength;
	}
	return result;
}
