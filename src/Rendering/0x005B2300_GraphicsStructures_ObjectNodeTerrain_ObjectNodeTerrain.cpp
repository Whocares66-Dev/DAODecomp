// Candidate for 0x005B2300
// GraphicsStructures::ObjectNodeTerrain::~ObjectNodeTerrain.

class ResourceHandle;

namespace Renderer
{
class LightState
{
  public:
    ~LightState();
};
} // namespace Renderer

namespace Math
{
class Sphere
{
  public:
    virtual ~Sphere()
    {
    }
    char pad[0x3c];
};
} // namespace Math

namespace std
{
struct wstring
{
    int pad[7];
    ~wstring();
};
} // namespace std

namespace Multithreading
{
template <class T> class SynchSafePointer
{
  public:
    char pad[0x10];
    ~SynchSafePointer()
    {
        Release();
    }
    void Release();
};
} // namespace Multithreading

namespace Graphics
{
class IAnimatableNode
{
  public:
    virtual ~IAnimatableNode()
    {
    }
};

class ISimulatableNode
{
  public:
    virtual ~ISimulatableNode()
    {
    }
};

class IFaceAnimatableNode
{
  public:
    virtual ~IFaceAnimatableNode()
    {
    }
};

class IMemoryFootprint
{
  public:
    virtual ~IMemoryFootprint()
    {
    }
};

class IRenderableNode
{
  public:
    virtual ~IRenderableNode();
    char pad[0x24];
};
} // namespace Graphics

namespace GraphicsStructures
{
class ObjectNode : public Graphics::IAnimatableNode,
                   public Graphics::ISimulatableNode,
                   public Graphics::IFaceAnimatableNode,
                   public Graphics::IMemoryFootprint
{
  public:
    virtual ~ObjectNode();
    char pad[0x180 - 0x10];
};

class IObjectNodeTerrain : public Graphics::IRenderableNode
{
  public:
    virtual ~IObjectNodeTerrain()
    {
    }
};

class ObjectNodeTerrain : public ObjectNode, public IObjectNodeTerrain
{
  public:
    virtual ~ObjectNodeTerrain();
    char pad0[4];
    Multithreading::SynchSafePointer<ResourceHandle> synch1ac;
    std::wstring s1bc;
    std::wstring s1d8;
    std::wstring s1f4;
    Math::Sphere sphere210;
    Renderer::LightState light250;
};
} // namespace GraphicsStructures

// FUNCTION: 0x005B2300
GraphicsStructures::ObjectNodeTerrain::~ObjectNodeTerrain()
{
}
