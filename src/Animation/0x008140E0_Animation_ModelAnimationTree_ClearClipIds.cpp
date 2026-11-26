#include "ECBase/ECDynArray.h"
void __cdecl _invalid_parameter_noinfo();



namespace Animation {
class IModelAnimationTree {
public:
};

class ModelAnimationTree : public Animation::IModelAnimationTree {
public:
	class Entry {
	public:
		int pad0[2];
		int pad1[1];
		float weight;
		int unk10;
		int unk14;
		int unk18;
		int unk1C;
		float rate;
		float unk24;
		int unk28;
		unsigned short clipId;
		unsigned short playhead;
		unsigned short unk30;
		bool alive;
	};

	virtual void ClearClipIds();

	int pad0[3];
	ECBase::ECDynArray<Entry> entries;
};
}

using namespace Animation;

// FUNCTION: 0x008140E0
void ModelAnimationTree::ClearClipIds()
{
	unsigned count = entries.size();
	for (unsigned i = 0; i < count; ++i) {
		entries[i].clipId = 0xffff;
	}
}




