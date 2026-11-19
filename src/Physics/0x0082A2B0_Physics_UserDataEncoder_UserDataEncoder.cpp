namespace std {
template<class T> class vector {
public:
    vector(unsigned int count = 0);
    void resize(unsigned int n);
    ~vector();
    int pad[4];
};
}

namespace Core {
struct VectorHelper {
    template<class T> void VectorReserveIfLarger(unsigned int n);
};
}

class PhysicsScene;

namespace Physics {
class ActorUserRecord;
class ShapeUserRecord;

class NXU_userNotify {
public:
    virtual ~NXU_userNotify();
};

class UserDataEncoder : public NXU_userNotify {
public:
    int unk4;
    int unk8;
    std::vector<ActorUserRecord> actors;
    std::vector<ShapeUserRecord> shapes;
    std::vector<unsigned int> indices;
    int unk3C;
    int unk40;
    PhysicsScene* scene44;
    UserDataEncoder(int count, PhysicsScene* scene);
    virtual ~UserDataEncoder();
    virtual void NXU_notifyTriangleMesh(void* triangleMesh, void* unused);
};
}

// FUNCTION: 0x0082A2B0
Physics::UserDataEncoder::UserDataEncoder(int count, PhysicsScene* scene)
{
    unk4 = 0;
    unk8 = 0;
    unk3C = 0;
    unk40 = 0;
    scene44 = scene;
    actors.resize(count);
    shapes.resize(count * 2);
    ((Core::VectorHelper*)&indices)->VectorReserveIfLarger<unsigned int>(count * 2);
}
