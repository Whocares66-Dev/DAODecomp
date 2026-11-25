#include "VC8VectorAccess.h"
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
		int tween;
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
		bool IsActive() const { return alive; }
	};

	virtual bool IsActive(int index);
	Entry* GetEntryAt(int index) {
		Entry* e = 0;
		if (index != -1) {
			if ((unsigned)index < entries.size()) {
				e = VC8VectorFirst(entries) + index;
			} else {
				e = &ECBase::ECDynArray<Entry>::s_default;
			}
		}
		return e;
	}

	int pad0[3];
	ECBase::ECDynArray<Entry> entries;
};
}

using namespace Animation;

// FUNCTION: 0x008139B0
bool ModelAnimationTree::IsActive(int index)
{
	Entry* e = 0;
	if (index != -1) {
		e = &entries[index];
	}
	return e->alive;
}
