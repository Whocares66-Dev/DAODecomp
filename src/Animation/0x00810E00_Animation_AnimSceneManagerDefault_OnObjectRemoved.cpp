// Candidate for 0x00810E00 Animation::AnimSceneManagerDefault::OnObjectRemoved.

namespace Core {
class VectorU32 {
public:
    void VectorRemoveValueUnordered(const unsigned int& value);
};
}

namespace Multithreading {
class TaskGroup {
public:
    ~TaskGroup();
};
}

namespace Graphics {
class ISceneSubManager {
public:
    virtual ~ISceneSubManager() throw();
    virtual void PrepareFrame();
    virtual void vf08();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void WaitUpdate();
    virtual void OnObjectAdded(void* object) = 0;
    virtual void vf18();
    virtual void OnObjectRemoved(void* object) = 0;
    virtual void OnObjectEvent(void* object, int kind);
private:
    int kind;
    void* scene;
};
}

class SceneObjectStub {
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
    virtual void* vf4C();
};

class IdHolderStub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual unsigned int vf08();
};

namespace Animation {
class AnimSceneManagerDefault : public Graphics::ISceneSubManager, public Multithreading::TaskGroup {
public:
    virtual ~AnimSceneManagerDefault();
    virtual void BeginUpdate(void* unused1, void* unused2);
    virtual void WaitUpdate();
    virtual void OnObjectAdded(void* object);
    virtual void OnObjectRemoved(void* object);
private:
    int pad0[12];
};
}

// FUNCTION: 0x00810E00
void Animation::AnimSceneManagerDefault::OnObjectRemoved(void* object)
{
    SceneObjectStub* obj = (SceneObjectStub*)object;
    IdHolderStub* id = (IdHolderStub*)obj->vf4C();
    if (id != 0) {
        unsigned int value = id->vf08();
        Core::VectorU32* vec = (Core::VectorU32*)&this->pad0[9];
        vec->VectorRemoveValueUnordered(value);
    }
}
