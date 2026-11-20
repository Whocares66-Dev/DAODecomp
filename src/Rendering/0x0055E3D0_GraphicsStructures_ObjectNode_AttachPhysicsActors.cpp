// Candidate for 0x0055E3D0 GraphicsStructures::ObjectNode::AttachPhysicsActors.

namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode() {}
    virtual void GetModelSpaceMatrix() = 0;
    virtual void GetWorldTranslation(float *pos4) = 0;
    virtual void GetWorldRotation(float *quat4) = 0;
    virtual void UpdateAndGetWorldTranslation(float *pos4) = 0;
    virtual void UpdateAndGetWorldRotation(float *quat4) = 0;
    virtual void EnsureTransformsUpdated() = 0;
    virtual void GetVertexStreamMask() = 0;
    virtual void GetLocalTranslation() = 0;
    virtual void GetBindMatrices(float *bind16, float *inverseBind16) = 0;
    virtual void *GetName() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void GetKind() = 0;
    virtual void *GetExportValue(int id, unsigned char *found) = 0;
    virtual void SetRoom() = 0;
    virtual void vf40() = 0;
    virtual void UpdateWorldTransform() = 0;
    virtual void UpdateBindPose() = 0;
    virtual void ApplyMorph() = 0;
    virtual void BakeWorldPlacement() = 0;
    virtual void CreatePhysicsActors(void *physicsScene) = 0;
    virtual void AttachPhysicsActors(void *physicsScene) = 0;
};
}

namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode() {}
    virtual void GetWorldMatrix(void* outMatrix) = 0;
};
}

namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode() {}
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
};
}

class Stub { public: void* GetAddress_0x64(); };

class ObjectNodeBlueprint {
public:
    int pad0[0x11c / 4];
    Stub* physicsDescription;
};

class PhysicsActor {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf4C(void* other);
};

class PhysicsScene {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* CreateActor(void* desc);
};



namespace GraphicsStructures { class ObjectNode; }

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unk1C;
    int size() const { return first == 0 ? 0 : last - first; }
    static T s_default;
};
}

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    virtual void AttachPhysicsActors(void *physicsScene);
    ECBase::ECDynArray<ObjectNode*> children;  // +0x10
    int pad1[(0x174 - 0x20) / 4];
    ObjectNodeBlueprint* blueprint;  // +0x174
    void SetPhysicsActor(void* actor);
    ObjectNodeBlueprint* GetBlueprint() { return blueprint; }
};
}

// FUNCTION: 0x0055E3D0
void GraphicsStructures::ObjectNode::AttachPhysicsActors(void* physicsScene)
{
    int count = children.first == 0 ? 0 : children.last - children.first;
    for (int i = 0; i < count; ++i) {
        ObjectNode** elem;
        if ((unsigned)i < (unsigned)children.size()) {
            elem = children.first + i;
        } else {
            elem = &ECBase::ECDynArray<ObjectNode*>::s_default;
        }
        (*elem)->AttachPhysicsActors(physicsScene);
    }
    Stub* description = blueprint->physicsDescription;
    if (description) {
        void* actor = ((PhysicsScene*)physicsScene)->CreateActor(description->GetAddress_0x64());
        if (actor != 0) {
            SetPhysicsActor(actor);
            ((PhysicsActor*)actor)->vf4C(static_cast<Physics::ISimulatableNode*>(this));
        }
    }
}

