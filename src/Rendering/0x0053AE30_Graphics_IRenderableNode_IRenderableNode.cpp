#include <windows.h>

namespace Umbra {
class ReferenceCount {
public:
    void* getUserPointer();
    void setUserPointer(void* p);
    void release();
};
}

namespace std {
template<class T> class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {
class IRenderableNode {
public:
    int pad4[2];
    int stamp;
    std::vector<void*> items;
    void* umbraBlock;
    int flags;

    virtual int GetPrimitiveCount();
    virtual void GetVertexCount();
    virtual void GetWorldMatrix();
    virtual void GetModelWorldMatrix();
    virtual void GetNameAdj();
    virtual void Render(void* context);
    virtual void* GetMaterialInstance();
    virtual void GetKindAdj();
    virtual void vf20();
    virtual void SetTintColor();
    virtual void SetClearColor(float* rgba);
    virtual void vf2C();
    virtual void vf30();
    virtual void GetUserParamName(void* out);
    virtual void GetOwnerObject();
    virtual void vf3C();
    virtual void UpdateBonePalette();
    virtual void RenderPasses(void* context, int a, int b);
    virtual bool SetMatrixParameter(unsigned int name, void* matrix);
    virtual bool SetVector4ArrayParameter(int name, void* array);
    virtual unsigned char SetVectorParameter(void* name, void* value);
    virtual unsigned char SetFloatParameter(void* name, float value);
    virtual bool SetTextureParameter(void* name, void* texture);
    virtual bool RemoveTextureParameter(unsigned int name);
    virtual bool GetTextureDefaultName(void* name, void* out);
    virtual void SetFlagBit4(unsigned char on);
    virtual void* GetLightState();
    virtual void GetRoomId();
    virtual void* GetBoundingSphere();
    virtual void GetWorldTranslationXYZ(float* out);
    virtual void vf78();
    virtual unsigned char GetWorldBoundingSphere(void* sphere);
    virtual void vf80();
    virtual void* GetOwnerRenderable();
    virtual ~IRenderableNode();
};
}

struct UmbraBlock {
    Umbra::ReferenceCount* a;
    Umbra::ReferenceCount* b;
    Umbra::ReferenceCount* c;
};

// FUNCTION: 0x0053AE30
Graphics::IRenderableNode::~IRenderableNode()
{
    UmbraBlock* p = (UmbraBlock*)this->umbraBlock;
    if (p != 0) {
        Umbra::ReferenceCount* a = p->a;
        if (a != 0) {
            void* u = a->getUserPointer();
            operator delete(u);
            a->setUserPointer(0);
            a->release();
        }
        if (p->b != 0) {
            void* u = p->b->getUserPointer();
            if (u != 0) {
                operator delete(u);
            }
            p->b->release();
            p->b = 0;
        }
        if (p->c != 0) {
            p->c->release();
        }
        operator delete(p);
    }
    this->umbraBlock = 0;
}
