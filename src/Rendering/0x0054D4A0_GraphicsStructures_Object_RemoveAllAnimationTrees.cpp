// Candidate for 0x0054D4A0 GraphicsStructures::Object::RemoveAllAnimationTrees. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Animation {
class ModelAnimationTree;
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void DeleteAll(bool deleteElements);
private:
    int pad0[4];
};
}

namespace GraphicsStructures {
class Object {
public:
    void RemoveAllAnimationTrees();
private:
    int pad0[0x17C / 4];
    ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;
};
}

// FUNCTION: 0x0054D4A0
void GraphicsStructures::Object::RemoveAllAnimationTrees()
{
    animationTrees.DeleteAll(false);
}
