#include "Animation/ModelAnimationTree.h"
#include "VC8VectorAccess.h"
#include "ECBase/ECDynArray.h"


namespace Animation {
class IModelAnimationTree {
public:
};

}

using namespace Animation;

// FUNCTION: 0x00813E60
float ModelAnimationTree::GetClipLength(void* node)
{
	float result = -1.0f;
	int idx = FindNode(node);
	if (idx != -1) {
		Entry* e;
		if ((unsigned)idx < entries.size()) {
			e = VC8VectorFirst(entries) + idx;
		} else {
			e = &ECBase::ECDynArray<Entry>::s_default;
		}
		if (e != 0) {
			result = e->GetClipLength();
		}
	}
	return result;
}
