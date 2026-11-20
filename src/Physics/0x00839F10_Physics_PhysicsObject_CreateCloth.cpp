namespace std {
template <class T>
struct vector {
    T* first;
    T* last;
    T* end;
    T* unk;
    void push_back(const T& v);
};
}

void* operator_new(unsigned int size);

namespace Physics {

class PhysicsObject;

class ClothDesc {
public:
    char pad0[0x68];
    int meshRef;
};

class PhysicsCloth {
public:
    int pad[9];
    PhysicsCloth(void* description, void* meshData, PhysicsObject* physicsObject, void* simulatableNode);
    bool Create(int arg);
};

class PhysicsOwner {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void* FindActorBySimulatableNodeName(void* arg);
};

class PhysicsObject {
public:
    int pad4[6];
    std::vector<unsigned int> cloths;
    PhysicsOwner* owner;
    PhysicsCloth* CreateCloth(ClothDesc* desc, PhysicsCloth* arg2, void* meshData);
};

}

__forceinline Physics::PhysicsCloth* Finalize(Physics::PhysicsCloth* c, Physics::ClothDesc* desc, std::vector<unsigned>* v)
{
    Physics::PhysicsCloth* result = c;
    c->Create(desc->meshRef);
    v->push_back(*(unsigned*)&c);
    return result;
}

// FUNCTION: 0x00839F10
Physics::PhysicsCloth* Physics::PhysicsObject::CreateCloth(ClothDesc* desc, Physics::PhysicsCloth* arg2, void* meshData)
{
    void* node = owner->FindActorBySimulatableNodeName(arg2);
    PhysicsCloth* c = new PhysicsCloth(desc, meshData, this, node);
    meshData = c;
    return Finalize((PhysicsCloth*)meshData, desc, &cloths);
}

