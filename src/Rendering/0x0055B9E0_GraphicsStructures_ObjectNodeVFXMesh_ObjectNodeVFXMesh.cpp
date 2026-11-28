namespace Math
{
struct Vector4f
{
    float x, y, z, w;
    Vector4f() : x(1.0f), y(1.0f), z(1.0f), w(1.0f)
    {
    }
};
} // namespace Math

namespace Graphics
{
class IAnimatableNode
{
  public:
    virtual ~IAnimatableNode()
    {
    }
};
class IRenderableNode
{
  public:
    virtual ~IRenderableNode()
    {
    }
    char pad[0x28];
};
} // namespace Graphics
namespace Physics
{
class ISimulatableNode
{
  public:
    virtual ~ISimulatableNode()
    {
    }
};
} // namespace Physics
namespace FacialAnimation
{
class IFaceAnimatableNode
{
  public:
    virtual ~IFaceAnimatableNode()
    {
    }
};
} // namespace FacialAnimation
namespace Graphics
{
class IMemoryFootprint
{
  public:
    virtual ~IMemoryFootprint()
    {
    }
};
} // namespace Graphics

namespace GraphicsStructures
{
class ObjectNode : public Graphics::IAnimatableNode,
                   public Physics::ISimulatableNode,
                   public FacialAnimation::IFaceAnimatableNode,
                   public Graphics::IMemoryFootprint
{
  public:
    char pad0[0x180 - 0x10];
};

class IObjectNodeMesh
{
  public:
    virtual ~IObjectNodeMesh()
    {
    }
};

class ObjectNodeMesh : public ObjectNode, public Graphics::IRenderableNode, public IObjectNodeMesh
{
  public:
    ObjectNodeMesh(void *owner, void *blueprint);
    char pad1[0x1d0 - 0x1b0];
};

class ObjectNodeVFXMesh : public ObjectNodeMesh
{
  public:
    ObjectNodeVFXMesh(void *owner, void *blueprint);
    virtual void Render(void *context)
    {
    }
    virtual ~ObjectNodeVFXMesh()
    {
    }
    Math::Vector4f field1D0;
};
} // namespace GraphicsStructures

// FUNCTION: 0x0055B9E0
GraphicsStructures::ObjectNodeVFXMesh::ObjectNodeVFXMesh(void *owner, void *blueprint)
    : ObjectNodeMesh(owner, blueprint)
{
}
