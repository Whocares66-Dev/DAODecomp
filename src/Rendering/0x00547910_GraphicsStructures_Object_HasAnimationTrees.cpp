namespace GraphicsStructures {
class ModelAnimationTree;

class Object {
public:
    bool HasAnimationTrees();
private:
    int pad0[0x180 / 4];
    ModelAnimationTree** animationTreesFirst;
    ModelAnimationTree** animationTreesLast;
};
}

// FUNCTION: 0x00547910
bool GraphicsStructures::Object::HasAnimationTrees()
{
    int count = animationTreesFirst == 0 ? 0 : (int)(animationTreesLast - animationTreesFirst);
    return (unsigned)count > 0;
}
