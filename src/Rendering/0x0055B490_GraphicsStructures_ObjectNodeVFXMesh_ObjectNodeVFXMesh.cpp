// best attempt, score 8 (0 = match), Claude Sonnet 5.5: Bytes MATCH (0 bytes
// differ), score 8 = 2 reference-name problems. I named IRenderableNode slots
// from the library and added overrides in ObjectNodeMesh and VFXMesh, which
// fixed the other 14. Left: NAME: 0x004597B0 Renderer::SetClearColor cannot be
// right in IRenderableNode slot 0x28 (a Renderer:: method, not a
// renderable-node one). NAME: 0x005B2430
// ObjectNode::GetWorldTranslationXYZ`adjustor{384}' is an adjustor thunk of
// ObjectNode's method, so it cannot be declared as an IRenderableNode slot.
// Candidate is the best one. Candidate for 0x0055B490
// GraphicsStructures::ObjectNodeVFXMesh::~ObjectNodeVFXMesh

namespace Graphics
{
class IAnimatableNode
{
  public:
    virtual ~IAnimatableNode();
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

namespace Graphics
{
class IMemoryFootprint
{
  public:
    virtual ~IMemoryFootprint();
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
    int pad0[(0x180 - 0x10) / 4];
    virtual ~ObjectNode();
};
} // namespace GraphicsStructures

namespace Graphics
{
class IRenderableNode
{
  public:
    int pad0[0x28 / 4];
    virtual int GetPrimitiveCount();
    virtual void GetVertexCount();
    virtual void GetWorldMatrix();
    virtual void GetModelWorldMatrix();
    virtual void GetNameAdj();
    virtual void Render(void *context);
    virtual void *GetMaterialInstance();
    virtual void GetKindAdj();
    virtual void vf20();
    virtual void SetTintColor();
    virtual void SetClearColor(float *rgba);
    virtual void vf2C();
    virtual void vf30();
    virtual void GetUserParamName(void *out);
    virtual void GetOwnerObject();
    virtual void vf3C();
    virtual void UpdateBonePalette();
    virtual void RenderPasses(void *context, int a, int b);
    virtual bool SetMatrixParameter(unsigned int name, void *matrix);
    virtual bool SetVector4ArrayParameter(int name, void *array);
    virtual unsigned char SetVectorParameter(void *name, void *value);
    virtual unsigned char SetFloatParameter(void *name, float value);
    virtual bool SetTextureParameter(void *name, void *texture);
    virtual bool RemoveTextureParameter(unsigned int name);
    virtual bool GetTextureDefaultName(void *name, void *out);
    virtual void SetFlagBit4(unsigned char on);
    virtual void *GetLightState();
    virtual void GetRoomId();
    virtual void *GetBoundingSphere();
    virtual void GetWorldTranslationXYZ(float *out);
    virtual void vf78();
    virtual unsigned char GetWorldBoundingSphere(void *sphere);
    virtual void vf80();
    virtual void GetOwnerRenderable();
    virtual ~IRenderableNode();
};
} // namespace Graphics

namespace GraphicsStructures
{
class IObjectNodeMesh
{
  public:
    virtual ~IObjectNodeMesh();
};
} // namespace GraphicsStructures

namespace GraphicsStructures
{
class ObjectNodeMesh : public GraphicsStructures::ObjectNode,
                       public Graphics::IRenderableNode,
                       public GraphicsStructures::IObjectNodeMesh
{
  public:
    virtual ~ObjectNodeMesh();
    virtual void SetTintColor();
    virtual void UpdateBonePalette();
    virtual void SetFlagBit4(unsigned char on);
    virtual unsigned char GetWorldBoundingSphere(void *sphere);
};
} // namespace GraphicsStructures

namespace GraphicsStructures
{
class ObjectNodeVFXMesh : public GraphicsStructures::ObjectNodeMesh
{
  public:
    virtual ~ObjectNodeVFXMesh();
    virtual void Render(void *context);
    virtual void RenderPasses(void *context, int a, int b);
};
} // namespace GraphicsStructures

namespace GraphicsStructures
{

// FUNCTION: 0x0055B490
ObjectNodeVFXMesh::~ObjectNodeVFXMesh()
{
}

} // namespace GraphicsStructures
