#include <windows.h>

namespace Umbra {
class ReferenceCount {
public:
    void release();
};
}

namespace std {
template <class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace Renderer {

class VirtualObject {
public:
    virtual ~VirtualObject();
};

class EclipseUmbraScene {
public:
    virtual ~EclipseUmbraScene();
    virtual void SetMeshObjectsUmbraProperty0(bool value);
    int pad0[4];
    VirtualObject* unk14;
    Umbra::ReferenceCount* unk18;
    Umbra::ReferenceCount* unk1C;
    Umbra::ReferenceCount* unk20;
    Umbra::ReferenceCount* unk24;
    int unk28;
    Umbra::ReferenceCount* unk2C;
    int pad30[8];
    std::vector<void*> unk50;
    std::vector<void*> unk60;
};
}

// FUNCTION: 0x004672D0
Renderer::EclipseUmbraScene::~EclipseUmbraScene()
{
    unk2C->release();
    unk2C = 0;
    unk24->release();
    unk24 = 0;
    unk18->release();
    unk18 = 0;
    unk1C->release();
    unk1C = 0;
    unk20->release();
    VirtualObject* p = unk14;
    unk20 = 0;
    if (p != 0) {
        delete p;
    }
    unk14 = 0;
}
