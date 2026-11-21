#include "Physics/ISimulatable.h"  // verified class header (tools/adopt.py)
struct ECHeader8 {
    int a;
    int b;
};

namespace std {
template<class T>
struct list {
    int raw[4];
    void push_back(const T& v);
};
template<class T>
struct vector {
    int raw[4];
    void push_back(const T& v);
};
}

namespace Graphics {
class ISceneInstance;
class IAnimatable {
public:
    virtual ~IAnimatable();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual bool vf70();
    virtual bool vf74(int n);
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual unsigned int vfA4();
    virtual void SetScene(Graphics::ISceneInstance* scene);

};
class IRenderable { public: virtual void UpdateTransforms(int force); };
class IBaseObject {
public:
    virtual ~IBaseObject();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual bool vf70();
    virtual bool vf74(int n);
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual unsigned int GetFlags();
    virtual void vfA8(void* scene);
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
};
}
namespace Physics {  }
namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject, public Physics::ISimulatable {};
}

namespace Physics {
class PhysicsScene {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual bool vf94();
};
class PhysicsManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10(PhysicsScene* scene, ISimulatable* obj);
};
}

namespace Graphics {
class ISceneInstance {
public:
    virtual void OnObjectAdded(IBaseObject* obj);
    int pad0[0x23];
    std::list<GraphicsStructures::Object*> objects;   // +0x90
    int pad1[4];
    std::vector<unsigned int> updateObjects;          // +0xB0
    int pad2[2];
    Physics::PhysicsManager* physicsManager;  // +0xC8
    Physics::PhysicsScene* physicsScene;      // +0xCC
    void AddObject(IBaseObject* obj, bool flag);
};
}

// FUNCTION: 0x0053A260
void Graphics::ISceneInstance::AddObject(IBaseObject* obj, bool flag)
{
    if (obj != 0) {
        GraphicsStructures::Object* p = static_cast<GraphicsStructures::Object*>(obj);
        obj = reinterpret_cast<IBaseObject*>(p);
        if (p != 0) {
            objects.push_back(*(GraphicsStructures::Object**)&obj);
            __assume(p != 0);
            IBaseObject* orig = &static_cast<IBaseObject&>(*p);
            OnObjectAdded(orig);
            p->SetScene(this);
            if (flag && physicsManager != 0) {
                if (!physicsScene->vf94() || (orig->GetFlags() & 0x40) == 0 || orig->vf74(10)) {
                    static_cast<IRenderable&>(*p).UpdateTransforms(0);
                    physicsManager->vf10(physicsScene, &static_cast<Physics::ISimulatable&>(*p));
                }
            }
            if ((orig->GetFlags() & 0x40) == 0)
                updateObjects.push_back(*(unsigned int*)&obj);
            orig->vf154();
        }
    }
}
