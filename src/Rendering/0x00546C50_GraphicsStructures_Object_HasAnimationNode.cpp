#include "GraphicsStructures/Object.h"
#include "Animation/ModelAnimationTree.h"

// FUNCTION: 0x00546C50
// The first argument is the node's name, the second the tree's (an empty tree name searches every tree).
bool GraphicsStructures::Object::HasAnimationNode(const ECBase::ECString& nodeName, const ECBase::ECString& treeName)
{
    bool found = false;
    if (treeName.size() != 0) {
        Animation::ModelAnimationTree* tree = FindAnimationTree(const_cast<ECBase::ECString*>(&treeName));
        if (tree != 0) {
            found = tree->HasNode(nodeName.c_str());
        }
    } else {
        unsigned i = 0;
        while (i < animationTrees.InlineSize() && !found) {
            Animation::ModelAnimationTree* tree = animationTrees[i];
            found = tree->HasNode(nodeName.c_str());
            ++i;
        }
    }
    return found;
}