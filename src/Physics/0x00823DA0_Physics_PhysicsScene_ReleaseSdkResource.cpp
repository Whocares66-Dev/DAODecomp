namespace Core {
class VectorBase {
public:
    void VectorRemoveValue(void** value);
};
}

class PhysicsSceneOwnerObj;
class PhysicsSceneReleaser;

class PhysicsSceneOwnerObj {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf50(); virtual void vf51();
    virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55();
    virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59();
    virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63();
    virtual void vf64(); virtual void vf65(); virtual void vf66(); virtual void vf67();
    virtual void vf68(); virtual void vf69(); virtual void vf70(); virtual void vf71();
    virtual void vf72(); virtual void vf73(); virtual void vf74(); virtual void vf75();
    virtual void vf76(); virtual void vf77(); virtual void vf78(); virtual void vf79();
    virtual void vf80(); virtual void vf81(); virtual void vf82(); virtual void vf83();
    virtual void vf84();
    virtual PhysicsSceneReleaser* vf85();
};

class PhysicsSceneReleaser {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8();
    virtual void Release(void* resource);
};

namespace Physics {
class PhysicsScene {
public:
    virtual void Step();
    char pad0[0x20];                    // +0x04 .. +0x24
    PhysicsSceneOwnerObj* unk24;        // +0x24
    char pad1[0xCC];                    // +0x28 .. +0xF4
    Core::VectorBase unkF4;             // +0xF4
    void ReleaseSdkResource(void* triangleMesh);
};
}

// FUNCTION: 0x00823DA0
namespace Physics {
void PhysicsScene::ReleaseSdkResource(void* triangleMesh)
{
    void* mesh = triangleMesh;
    if (mesh != 0) {
        unkF4.VectorRemoveValue(&triangleMesh);
        PhysicsSceneReleaser* r = unk24->vf85();
        r->Release(mesh);
    }
}
}
