#include "Animation/ModelAnimationTree.h"
#include <vector>
namespace Animation {
struct BlendTreeNode {
	int pad[8];
};
}





// FUNCTION: 0x00814FA0
bool Animation::ModelAnimationTree::AppendCachedRoot(std::vector<BlendTreeNode>* normalNodes)
{
	if (weight > 0) {
		normalNodes->push_back(*reinterpret_cast<BlendTreeNode*>(&unk20));
		return true;
	}
	return false;
}
