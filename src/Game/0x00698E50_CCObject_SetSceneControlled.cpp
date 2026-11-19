// Candidate for 0x00698E50 CCObject::SetSceneControlled.

namespace SmartData {
class Attribute {
public:
    int pad[4];
    unsigned int Get();
};
}

class EffectsStub {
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
    virtual unsigned char IsActive();
};

namespace Core {
class SceneVector {
public:
    int VectorIndexOf(unsigned int* value);
    void VectorRemoveValue(void* value);
};
}

namespace std {
template<class T> class vector {
public:
    void push_back(void* value);
};
}

class CCObject {
public:
    int pad0;
    SmartData::Attribute attr;
    int pad1[(0x70 - 0x14) / 4];
    EffectsStub fx;
    char pad2[0x23e - 0x74];
    unsigned char sceneControlled;
    void SetSceneControlled(unsigned int scene);
};

extern Core::SceneVector DAT_00C33C6C;

// FUNCTION: 0x00698E50
void CCObject::SetSceneControlled(unsigned int scene)
{
    sceneControlled = (unsigned char)scene;
    if ((unsigned char)scene != 0 && fx.IsActive()) {
        scene = attr.Get();
        int idx = DAT_00C33C6C.VectorIndexOf(&scene);
        if (idx != -1) {
            return;
        }
        ((std::vector<void*>&)DAT_00C33C6C).push_back(&scene);
        return;
    }
    scene = attr.Get();
    DAT_00C33C6C.VectorRemoveValue(&scene);
}
