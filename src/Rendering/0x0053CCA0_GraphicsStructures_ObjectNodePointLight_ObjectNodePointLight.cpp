namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode();
    virtual void GetModelSpaceMatrix();
    virtual void GetWorldTranslation(float *pos4);
    virtual void GetWorldRotation(float *quat4);
    virtual void UpdateAndGetWorldTranslation(float *pos4);
    virtual void UpdateAndGetWorldRotation(float *quat4);
    virtual void EnsureTransformsUpdated();
    virtual void GetVertexStreamMask();
    virtual void GetLocalTranslation();
    virtual void GetBindMatrices(float *bind16, float *inverseBind16);
    virtual void *GetName();
    virtual void vf2C();
    virtual void vf30();
};
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int *a, int *b);
};
}

namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode();
    virtual void GetWorldMatrix(void *outMatrix);
    virtual void GetPhysicsActor();
    virtual void GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void Update();
};
}

namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode();
    virtual void SetFaceFXTransform(const float *rotation4, const float *translation4, int unused);
    virtual void GetOrCreateVector4ArrayParameter();
    virtual int SetVector4ArrayParameter(void *thisAt8, const wchar_t *name, void *values);
};
}

namespace GraphicsStructures {

class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNode();
    virtual void GetModelSpaceMatrix();
    virtual void GetWorldTranslation(float *pos4);
    virtual void GetWorldRotation(float *quat4);
    virtual void UpdateAndGetWorldTranslation(float *pos4);
    virtual void UpdateAndGetWorldRotation(float *quat4);
    virtual void EnsureTransformsUpdated();
    virtual void GetVertexStreamMask();
    virtual void GetLocalTranslation();
    virtual void GetBindMatrices(float *bind16, float *inverseBind16);
    virtual void *GetName();
    virtual void GetWorldMatrix(void *outMatrix);
    virtual void GetPhysicsActor();
    virtual void GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void SetFaceFXTransform(const float *rotation4, const float *translation4, int unused);
    virtual void GetOrCreateVector4ArrayParameter();
    virtual int SetVector4ArrayParameter(void *thisAt8, const wchar_t *name, void *values);
    virtual void GetMemoryFootprint(int *a, int *b);
    virtual void GetKind();
    virtual void *GetExportValue(int id, unsigned char *found);
    virtual void SetRoom();
    virtual void vf40();
    virtual void UpdateWorldTransform();
    virtual void UpdateBindPose();
    virtual void ApplyMorph();
    virtual void BakeWorldPlacement();
    virtual void CreatePhysicsActors(void *physicsScene);
    virtual void AttachPhysicsActors(void *physicsScene);
    virtual void DetachPhysicsActors(void *arg);
    virtual void IsWorldPlacementBaked();
    virtual void AttachToObject();
    virtual void ClearAttachDependency();
    virtual void DeleteAttachDependency();
    virtual void CollectResourceFootprint(void *visitor);
    virtual void GetWorldTranslationXYZ(float *xyz);
    virtual void CopyLocalTransformFrom(const void *other);
    virtual void GetSimulatableNode();
    virtual void SetOwner(void *owner);
    char pad0[0x180 - 0x10];
};

class ILight {
public:
    virtual ~ILight();
    virtual void MarkPriority();
    virtual void GetPosition();
    virtual void *GetName();
    virtual void vf10();
    virtual void Get();
};

class ObjectNodeLight : public ObjectNode, public ILight {
public:
    ObjectNodeLight(void *a, void *b);
    virtual ~ObjectNodeLight();
    virtual void Score();
    virtual void RefreshBrightness();
    virtual void GetKind();
    virtual void *GetExportValue(int id, unsigned char *found);
    virtual void SetRoom();
    virtual void GetMemoryFootprint(int *a, int *b);
    virtual void MarkPriority();
    virtual void GetPosition();
    virtual void *GetName();
    virtual void vf10();
    virtual void Get();
    float score;
    void *room;
    int affectDomain;
    int mmhId;
    bool priority;
    bool canBeOccluded;
    char useVariationTint;
    unsigned char version;
};

struct Color4 {
    float v[4];
    Color4() { v[0] = 0.0f; v[1] = 0.0f; v[2] = 0.0f; v[3] = 0.0f; }
};

class ObjectNodePointLight : public ObjectNodeLight {
public:
    ObjectNodePointLight(void *a, void *b);
    virtual ~ObjectNodePointLight();
    virtual void *GetExportValue(int id, unsigned char *found);
    virtual void Score();
    virtual void RefreshBrightness();
    virtual void GetMemoryFootprint(int *a, int *b);
    virtual void vf10();
    char pad0[0x1a0 - 0x198];
    Color4 color;
    float radius;
    float intensity;
    float brightness;
    float flickerMultiplier;
};

}

// FUNCTION: 0x0053CCA0
GraphicsStructures::ObjectNodePointLight::ObjectNodePointLight(void *a, void *b)
    : ObjectNodeLight(a, b), radius(0.0f), intensity(1.0f), flickerMultiplier(1.0f), brightness(0.0f)
{
}
