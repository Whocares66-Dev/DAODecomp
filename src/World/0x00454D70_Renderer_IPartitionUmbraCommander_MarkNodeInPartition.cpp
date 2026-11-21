#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    void NormalizeW();
    void* NormalizedW(float* source);
};
__declspec(align(16)) class Sphere {
public:
    virtual ~Sphere() {}
    int pad0[3];
    Vector4f center;
    float radius;
    Sphere();
};
class Matrix4x4f {
public:
    static float* __cdecl MultiplyVector4(float* out, float* matrix, float* v);
};
}

namespace std {
template<class T> class vector {
public:
    void push_back(const T& v);
};
}

namespace Umbra {
class Commander {
public:
    virtual ~Commander() {}
    virtual void command(unsigned int command);
    int unk4;
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int*, int*) = 0;
};
class IBaseObject : public IMemoryFootprint {
public:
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
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual unsigned int GetFlags() = 0;
};
}

namespace Graphics { class IRenderableNode; }

namespace Renderer {
namespace ShadowMaps {
extern float s_lightViewMatrix[16];
void __cdecl GetFrameStamp(int* out);

class Partition {
public:
    void AddSphere(float* center, float radius);
    int pad0[0x6b4/4];
    std::vector<unsigned int> unk6B4;
};
}

class IPartitionUmbraCommander : public Umbra::Commander {
public:
    virtual ~IPartitionUmbraCommander();
    virtual void command(unsigned int command);
    ShadowMaps::Partition* partition8;
    unsigned int unkC;
    unsigned int unk10;
    void MarkNodeInPartition(Graphics::IRenderableNode* node, Graphics::IBaseObject* bounds);
};
}

namespace Graphics {
struct IRenderableNode_data { unsigned int unk4, unk8; int stamp; };
class IRenderableNode {
public:
    virtual int GetPrimitiveCount();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual bool vf20();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12();
    virtual void vfunction13();
    virtual void vfunction14();
    virtual void vfunction15();
    virtual void vfunction16();
    virtual void vfunction17();
    virtual void vfunction18();
    virtual void vfunction19();
    virtual void vfunction20();
    virtual void vfunction21();
    virtual void vfunction22();
    virtual void vfunction23();
    virtual void vfunction24();
    virtual void vfunction25();
    virtual void vfunction26();
    virtual void vfunction27();
    virtual void vfunction28();
    virtual void vfunction29();
    virtual void vfunction30();
    virtual unsigned char GetWorldBoundingSphere(Math::Sphere* sphere);
    virtual void vfunction32();
    virtual void* GetOwnerRenderable();
    virtual ~IRenderableNode();
    IRenderableNode_data data;
    int pad10[(0x24 - 0x10)/4];
    unsigned int flags;
    void SyncUmbraProperties(unsigned int oldFlags);
};
}


// FUNCTION: 0x00454D70
void Renderer::IPartitionUmbraCommander::MarkNodeInPartition(Graphics::IRenderableNode* node, Graphics::IBaseObject* bounds)
{
    Math::Vector4f v;
    Math::Vector4f vs;
    Math::Vector4f out;
    Math::Sphere sphere;
    Graphics::IRenderableNode* n = node;

    Graphics::IRenderableNode_data* data = &n->data;
    if (n->GetWorldBoundingSphere(&sphere)) {
        if (!(n->flags & 0x400)) {
            if (n->vf20()) {
                if (data->unk8 != this->unk10) {
                    data->unk4 = this->unkC;
                    data->unk8 = this->unk10;
                } else {
                    data->unk4 |= this->unkC;
                }
                vs.x = 0.0f;
                vs.y = 0.0f;
                vs.z = 0.0f;
                v.x = sphere.center.x;
                v.y = sphere.center.y;
                v.z = sphere.center.z;
                v.w = 1.0f;
                vs.NormalizedW(Math::Matrix4x4f::MultiplyVector4((float*)&out, ShadowMaps::s_lightViewMatrix, (float*)&v));
                partition8->AddSphere((float*)&vs, sphere.radius);
                unsigned int b = bounds->GetFlags();
                unsigned int flags = n->flags;
                if (b & 0x20) {
                    n->flags = flags & 0xfffeffff;
                    if ((flags & 0xfffeffff) != flags) {
                        n->SyncUmbraProperties(flags);
                        n->data.stamp = -1;
                        return;
                    }
                } else {
                    n->flags = flags | 0x10000;
                    if ((flags | 0x10000) != flags) {
                        n->SyncUmbraProperties(flags);
                    }
                    unsigned int id = (unsigned int)node;
                    partition8->unk6B4.push_back(id);
                }
                n->data.stamp = -1;
            } else {
                ShadowMaps::GetFrameStamp((int*)&data->unk4);
            }
        } else {
            ShadowMaps::GetFrameStamp((int*)&data->unk4);
        }
    } else {
        ShadowMaps::GetFrameStamp((int*)&data->unk4);
    }
}
