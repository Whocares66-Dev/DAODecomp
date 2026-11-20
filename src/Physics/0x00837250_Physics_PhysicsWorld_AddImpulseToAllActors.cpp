extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template <class T>
class ECDynArray {
public:
    T* first;
    T* last;
    T* end;
    static T s_default;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return at(i);
        return s_default;
    }
};
}

namespace Physics {
class PhysicsScene {
public:
    void AddImpulseToAllActors(float* param_1, float* param_2);
};

class IPhysicsWorld {
public:
    virtual ~IPhysicsWorld();
    virtual void BeginUpdate() = 0;
    virtual void UpdateScene(void* scene) = 0;
    virtual void CreateScene() = 0;
    virtual void vfunction5(void* a, void* obj) = 0;
    virtual void vfunction6(void* a, void* obj) = 0;
    virtual void ReleaseScene() = 0;
    virtual void UpdateDebugLines(void* scene) = 0;
    virtual void AddImpulseToAllActors(unsigned int index, float* a, float* b) = 0;
    virtual void AddRadialImpulse() = 0;
};

class PhysicsWorld : public IPhysicsWorld {
public:
    virtual ~PhysicsWorld();
    virtual void BeginUpdate();
    virtual void UpdateScene(void* scene);
    virtual void CreateScene();
    virtual void vfunction5(void* a, void* obj);
    virtual void vfunction6(void* a, void* obj);
    virtual void ReleaseScene();
    virtual void UpdateDebugLines(void* scene);
    virtual void AddRadialImpulse();
    int unk0;
    ECBase::ECDynArray<PhysicsScene*> scenes;
    int unk14;
    bool unk1C;
    virtual void AddImpulseToAllActors(unsigned int index, float* a, float* b);
};
}

// FUNCTION: 0x00837250
void Physics::PhysicsWorld::AddImpulseToAllActors(unsigned int index, float* a, float* b)
{
    scenes[index]->AddImpulseToAllActors(a, b);
}
