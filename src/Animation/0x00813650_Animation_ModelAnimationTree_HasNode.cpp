#include "Animation/ModelAnimationTree.h"
namespace Animation {
class IModelAnimationTree {
public:
};

}

// FUNCTION: 0x00813650
bool Animation::ModelAnimationTree::HasNode(const void* nameKey)
{
	return FindNode(nameKey) != -1;
}
