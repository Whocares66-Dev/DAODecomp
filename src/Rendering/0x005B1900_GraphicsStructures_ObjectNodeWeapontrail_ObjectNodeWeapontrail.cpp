namespace std
{
template <class T> class vector
{
  public:
    vector(unsigned n);
    ~vector();
    int pad[4];
};
} // namespace std

namespace Graphics
{
class IAnimatableNode
{
  public:
    virtual ~IAnimatableNode();
};
class IMemoryFootprint
{
  public:
    virtual ~IMemoryFootprint();
};
} // namespace Graphics

namespace Physics
{
class ISimulatableNode
{
  public:
    virtual ~ISimulatableNode();
};
} // namespace Physics

namespace FacialAnimation
{
class IFaceAnimatableNode
{
  public:
    virtual ~IFaceAnimatableNode();
};
} // namespace FacialAnimation

namespace Stub
{
class ClearBlock
{
  public:
    ClearBlock()
    {
        ClearDword_0x0();
    }
    void *ClearDword_0x0();
    int unk;
};
} // namespace Stub

namespace GraphicsStructures
{
class ObjectNode : public Graphics::IAnimatableNode,
                   public Physics::ISimulatableNode,
                   public FacialAnimation::IFaceAnimatableNode,
                   public Graphics::IMemoryFootprint
{
  public:
    ObjectNode(void *a, void *b);
    int pad0[0x5c];
};
} // namespace GraphicsStructures

namespace Graphics
{
class IRenderableNode
{
  public:
    IRenderableNode() : field0xC(-1), items(0)
    {
        umbraBlock = 0;
        flags = 0x20000;
        field28 = -1;
    }
    virtual ~IRenderableNode();
    Stub::ClearBlock blk;
    int pad4;
    int field0xC;
    std::vector<void *> items;
    void *umbraBlock;
    unsigned flags;
    int field28;
};
} // namespace Graphics

namespace GraphicsStructures
{
struct Quat4
{
    float x, y, z, w;
    Quat4()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        w = 1.0f;
    }
};

struct TrailState
{
    bool enabled;
    bool resetPending;
    bool fading;
    bool curved;
    Quat4 previousRotation;
    float fadeProgress;
    TrailState()
    {
        enabled = false;
        resetPending = false;
        fadeProgress = 0.0f;
        fading = false;
    }
};

class ObjectNodeWeapontrail : public ObjectNode, public Graphics::IRenderableNode
{
  public:
    ObjectNodeWeapontrail(void *a, void *b);
    virtual ~ObjectNodeWeapontrail();
    float length1AC;
    void *segments1B0;
    int pad1B4[2];
    int segmentCount1BC;
    TrailState state;
};
} // namespace GraphicsStructures

// FUNCTION: 0x005B1900
GraphicsStructures::ObjectNodeWeapontrail::ObjectNodeWeapontrail(void *a, void *b) : ObjectNode(a, b)
{
}
