#include "Math/Vector4f.h"
#include "GraphicsStructures/ExportValue.h" // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();
namespace Animation
{
struct BlendTreeNode
{
    int pad[7];
    unsigned firstChild, childCount;
    float weight;
    int pad2[2];
};
} // namespace Animation
namespace Animation
{
class ModelAnimationTree;
struct ClipContribution
{
    int pad[4];
};
} // namespace Animation
namespace std
{
template <class T> class vector
{
  public:
    int unk0;
    T *first;
    T *last;
    T *end;
    void resize(unsigned n);
};
} // namespace std
namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    static T s_default;
    unsigned size() const
    {
        if (!this->first)
            return 0;
        return this->last - this->first;
    }
    T &at(unsigned i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return this->first[i];
    }
    T &operator[](unsigned i)
    {
        if (i < size())
            return at(i);
        return s_default;
    }
    T &back();
};
} // namespace ECBase
namespace Animation
{
class ModelAnimationTree
{
  public:
    void CollectActiveClips(ECBase::ECDynArray<Animation::BlendTreeNode> *, ECBase::ECDynArray<ClipContribution> *,
                            ECBase::ECDynArray<ClipContribution> *, Math::Vector4f *);
    bool AppendCachedRoot(std::vector<Animation::BlendTreeNode> *);
};
} // namespace Animation
namespace GraphicsStructures
{
class Object
{
  public:
    int pad0[0x17c / 4];
    ECBase::ECDynArray<Animation::ModelAnimationTree *> animationTrees;
    int pad1[(0x208 - 0x18c) / 4];
    ECBase::ECDynArray<Animation::BlendTreeNode> blendNodes;
    ECBase::ECDynArray<Animation::ClipContribution> overrideClips;
    ECBase::ECDynArray<Animation::ClipContribution> additiveClips;
    int pad2[(0x290 - 0x238) / 4];
    Math::Vector4f animationScale;
    bool HasAnimationTrees();
    void BuildClipLists(double);
};
} // namespace GraphicsStructures
// FUNCTION: 0x0054D4B0
void GraphicsStructures::Object::BuildClipLists(double)
{
    if (HasAnimationTrees() == true)
    {
        blendNodes.resize(0);
        additiveClips.resize(0);
        overrideClips.resize(0);
        unsigned i;
        for (i = 0; i < animationTrees.size(); ++i)
            animationTrees[i]->CollectActiveClips(&blendNodes, &overrideClips, &additiveClips, &animationScale);
        unsigned start = blendNodes.size();
        unsigned count = 0;
        for (i = 0; i < animationTrees.size(); ++i)
        {
            Animation::ModelAnimationTree *tree = animationTrees[i];
            if (tree->AppendCachedRoot(&blendNodes))
                ++count;
        }
        if (count > 1)
        {
            blendNodes.resize(blendNodes.size() + 1);
            Animation::BlendTreeNode &node = blendNodes.back();
            node.weight = 1.0f;
            node.firstChild = start;
            node.childCount = count;
        }
        for (i = 0; i < blendNodes.size(); ++i)
        {
            Animation::BlendTreeNode &node = blendNodes[i];
            float sum = 0.0f;
            unsigned j;
            for (j = 0; j < node.childCount; ++j)
                sum += blendNodes[node.firstChild + j].weight;
            for (j = 0; j < node.childCount; ++j)
                blendNodes[node.firstChild + j].weight /= sum;
        }
    }
}
