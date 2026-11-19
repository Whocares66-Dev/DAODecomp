#include <windows.h>

namespace Umbra {
class ReferenceCount {
public:
    void* getUserPointer();
    void setUserPointer(void* p);
    void release();
};
}

namespace ECMemory {
void operator_delete(void* p);
}

namespace Core {
template<class T>
class Vec {
public:
    void VectorRemoveValue(T* value);
};
}

namespace Renderer {
struct UmbraBinding {
    Umbra::ReferenceCount* ref0;
    int unk4;
    Umbra::ReferenceCount* ref8;
};

class SceneNode {
public:
    virtual ~SceneNode();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual int GetType();
};

class EclipseUmbraScene {
public:
    void ReleaseUmbraBinding(UmbraBinding* binding);
    void RemoveNode(void* node);
    char pad0[0x60];
    Core::Vec<void*> unk60;
};
}

// FUNCTION: 0x004675D0
void Renderer::EclipseUmbraScene::RemoveNode(void* node)
{
    void* key;
    int t = ((Renderer::SceneNode*)node)->GetType();
    switch (t) {
    case 6:
    case 7:
        key = (char*)node - 0x180;
        unk60.VectorRemoveValue((void**)&key);
        break;
    }
    Renderer::UmbraBinding* b = *(Renderer::UmbraBinding**)((char*)node + 0x20);
    if (b != 0) {
        Umbra::ReferenceCount* rc = b->ref0;
        if (rc != 0) {
            void* p = rc->getUserPointer();
            ECMemory::operator_delete(p);
            rc->setUserPointer(0);
            rc->release();
        }
        ReleaseUmbraBinding(*(Renderer::UmbraBinding**)((char*)node + 0x20));
        Umbra::ReferenceCount* r8 = (*(Renderer::UmbraBinding**)((char*)node + 0x20))->ref8;
        if (r8 != 0) {
            r8->release();
        }
        ECMemory::operator_delete(*(void**)((char*)node + 0x20));
        *(Renderer::UmbraBinding**)((char*)node + 0x20) = 0;
    }
}
