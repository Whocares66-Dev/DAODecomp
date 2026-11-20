extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Animation {
class ModelAnimationTree;
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T& At(unsigned int index) {
        if (index < size()) {
            return (*this)[index];
        }
        return s_default;
    }
    static T s_default;
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

namespace GraphicsStructures {

class Object {
public:
    unsigned int FindAnimationTreeIndex(void* treeName);
    bool PlayNodeOnTree(void* tree, void* nodeName, float speed, float startTime);
    bool PlayAnimationNode(void* treeName, void* nodeName, float speed, float startTime);
private:
    int pad0[0x17C / 4];
    ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;
};

}

// FUNCTION: 0x005486C0
bool GraphicsStructures::Object::PlayAnimationNode(void* treeName, void* nodeName, float speed, float startTime)
{
    unsigned int idx = FindAnimationTreeIndex(treeName);
    if (idx != 0xffffffff) {
        Animation::ModelAnimationTree* tree = animationTrees.At(idx);
        if (tree != 0)
            return PlayNodeOnTree(tree, nodeName, speed, startTime);
    }
    return false;
}
