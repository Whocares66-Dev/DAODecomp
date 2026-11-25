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
		int unk0;
		int pad4[12];
	};

	virtual int CountClips();

	int pad0[3];
	ECBase::ECDynArray<Entry> entries;
};
}

using namespace Animation;

// FUNCTION: 0x00814000
int ModelAnimationTree::CountClips()
{
	int count = 0;
	for (unsigned int i = 0; i < entries.size(); ++i) {
		if (entries[i].unk0 != 0)
			++count;
	}
	return count;
}
