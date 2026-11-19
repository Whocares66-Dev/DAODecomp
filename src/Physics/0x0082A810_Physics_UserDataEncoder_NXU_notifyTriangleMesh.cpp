namespace Physics {
class PhysicsScene {
public:
    void RecordLoadedTriangleMesh(void* triangleMesh);
};

class UserDataEncoder {
public:
    char pad0[0x44];
    PhysicsScene* scene44;
    void NXU_notifyTriangleMesh(void* triangleMesh, void* unused);
};
}

// FUNCTION: 0x0082A810
void Physics::UserDataEncoder::NXU_notifyTriangleMesh(void* triangleMesh, void* unused) {
    Physics::PhysicsScene* s = scene44;
    if (s != 0) {
        s->RecordLoadedTriangleMesh(triangleMesh);
    }
}
