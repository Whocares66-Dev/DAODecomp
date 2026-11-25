#include "Animation/ModelAnimationTree.h"
namespace Animation {
class IModelAnimationTree {
public:
};

}

using namespace Animation;

// FUNCTION: 0x00813630
float ModelAnimationTree::GetWeightByName(const void* name)
{
    int index = FindNode(name);
    return GetWeight(index);
}
