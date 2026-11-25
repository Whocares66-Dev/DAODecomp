#include "Animation/ModelAnimationTree.h"
#include "VC8VectorAccess.h"
#include "ECBase/ECDynArray.h"
namespace Animation {
class ModelAnimationTree;
}



namespace Animation {
class IModelAnimationTree {
public:
};

}

using namespace Animation;

// FUNCTION: 0x00813A80
bool ModelAnimationTree::SetSpeed(void* name, float speed)
{
	int idx = FindNode(name);
	if (idx != -1) {
		Entry* e;
		if ((unsigned)idx < entries.size()) {
			e = VC8VectorFirst(entries) + idx;
		} else {
			e = (Entry*)&ECBase::ECDynArray<Entry>::s_default;
		}
		if (e != 0) {
			double t = speed * 65535.0;
			e->rate = (float)(t / e->GetClipLength());
			return true;
		}
	}
	return false;
}
