namespace Graphics {
class IBaseObject {
public:
    virtual ~IBaseObject(); virtual void GetMemoryFootprint(int*, int*); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98();
    virtual void SetFlagBits(unsigned int flags);
    virtual void ClearFlagBits(unsigned int flags);
    virtual unsigned int GetFlags();
};

class IRenderable {
public:
    virtual void UpdateTransforms(int force);
};
}

namespace Graphics { class IAnimatable { public: virtual ~IAnimatable(); }; }
namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject { public: __forceinline unsigned int ReadFlags() { __assume(this != 0); return static_cast<Graphics::IBaseObject*>(this)->GetFlags(); } };
}

namespace Physics {
class PhysicsScene;
class ISimulatable;
class PhysicsWorld {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vfunction5(PhysicsScene* scene, ISimulatable* object);
};

}
namespace Graphics {
class ISceneInstance {
public:
    virtual void OnObjectAdded();
    virtual void OnObjectRemoved();
    virtual void HandleObjectEvent(IBaseObject* objectInterface, int event);
    int pad0[0x31];
    Physics::PhysicsWorld* physicsManager;
    Physics::PhysicsScene* physicsScene;
    void SetObjectDetached(IBaseObject* objectInterface, int mode);
};
}

// FUNCTION: 0x00537FB0
void Graphics::ISceneInstance::SetObjectDetached(IBaseObject* objectInterface, int mode)
{
    if (objectInterface != 0) {
        switch (mode) {
        case 2:
            if ((static_cast<GraphicsStructures::Object&>(*objectInterface).ReadFlags() & 2) != 0) {
                this->HandleObjectEvent(objectInterface, 2);
                ((IBaseObject*)objectInterface)->ClearFlagBits(2);
                if (physicsManager != 0) {
                    IRenderable* host = (IRenderable*)((char*)objectInterface - 4);
                    host->UpdateTransforms(0);
                    physicsManager->vfunction5(physicsScene, (Physics::ISimulatable*)((char*)objectInterface + 4));
                }
            }
            break;
        case 1:
            if ((static_cast<GraphicsStructures::Object&>(*objectInterface).ReadFlags() & 2) == 0) {
                ((IBaseObject*)objectInterface)->SetFlagBits(2);
                this->HandleObjectEvent(objectInterface, 1);
            }
            break;
        }
    }
}

