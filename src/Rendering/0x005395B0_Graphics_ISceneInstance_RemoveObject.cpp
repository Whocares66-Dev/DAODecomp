class Core {
public:
    int pad0[1];
    int begin;
    int end;
    template<class T> void VectorRemoveValue(T value);
    template<class T> void ListRemoveValue(T* value);
};

namespace ECBase {
class ECList {
public:
    int unk0;
    int* unk4;
    int unk8;
    int unkC;
    bool Contains(void* value);
};
}

// object at (arg - 8); the interface at +8 is the argument itself
class SceneObject {
public:
    virtual void vf00(int flags); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual bool vf74(int arg); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual unsigned int vfA4(); virtual void vfA8(int flag);
};

class PhysicsManager {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(void* scene, void* obj);
};

class PhysicsScene {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual bool vf94();
};

namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x23];
    ECBase::ECList objects;
    int pad1[4];
    int updateObjects[4];
    int pad2[2];
    PhysicsManager* physicsManager;
    PhysicsScene* physicsScene;
    virtual void vf00();
    virtual void vf04(void* obj);
    void RemoveObject(void* param_1, bool flag);
};
}

// FUNCTION: 0x005395B0
void Graphics::ISceneInstance::RemoveObject(void* param_1, bool flag)
{
    if (param_1 == 0) {
        return;
    }
    SceneObject* obj = (SceneObject*)((char*)param_1 - 8);
    void* local = obj;
    if (obj == 0) {
        return;
    }
    if (objects.Contains(&local)) {
        SceneObject* iface = (SceneObject*)((char*)obj + 8);
        if ((iface->vfA4() & 0x40) == 0) {
            ((Core*)updateObjects)->VectorRemoveValue<void*>((void*)&local);
        }
        ((Core*)&objects)->ListRemoveValue((unsigned int*)&local);
        this->vf04(iface);
        if (physicsManager != 0 && physicsScene != 0 &&
            (physicsScene->vf94() == 0 || (iface->vfA4() & 0x40) == 0 || iface->vf74(10))) {
            physicsManager->vf14(physicsScene, (char*)obj + 0xc);
        }
        obj->vfA8(0);
        if (flag) {
            ((SceneObject*)param_1)->vf00(1);
        }
    }
}
