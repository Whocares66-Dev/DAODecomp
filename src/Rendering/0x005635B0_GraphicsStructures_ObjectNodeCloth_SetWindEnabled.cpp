namespace Physics {

class PhysicsScene {
public:
    void SetClothParameter(void* nxCloth, float value, int parameter);
};

class ClothSceneRef {
public:
    int pad0;
    PhysicsScene* scene;
};

class PhysicsCloth {
public:
    int pad0[3];
    ClothSceneRef* sceneRef;
    int pad1[2];
    void* nxCloth;
};

}

namespace GraphicsStructures {

class ObjectNodeCloth {
public:
    void SetWindEnabled(bool enabled);
private:
    int pad0[0x3d4 / 4];
    Physics::PhysicsCloth* physicsCloth;
    int pad1[(0x490 - 0x3d8) / 4];
    bool windEnabled;
};

}

// FUNCTION: 0x005635B0
void GraphicsStructures::ObjectNodeCloth::SetWindEnabled(bool enabled)
{
    windEnabled = enabled;
    if (!enabled && physicsCloth != 0) {
        physicsCloth->sceneRef->scene->SetClothParameter(physicsCloth->nxCloth, 0.0f, 0xc);
        physicsCloth->sceneRef->scene->SetClothParameter(physicsCloth->nxCloth, 0.0f, 0xd);
        physicsCloth->sceneRef->scene->SetClothParameter(physicsCloth->nxCloth, 0.0f, 0xe);
    }
}
