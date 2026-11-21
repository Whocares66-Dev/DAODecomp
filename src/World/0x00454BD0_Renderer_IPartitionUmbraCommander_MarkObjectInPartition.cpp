#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IAnimatable.h"  // verified class header (tools/adopt.py)

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
    void* NormalizedW(float* source);
};
struct Matrix4x4f {
    static float* __cdecl MultiplyVector4(float* out, float* matrix, float* v);
};
}

struct Core {
    template<class T> void GetVectorRange(T** outBegin, T** outEnd);
};

namespace std {
template<class T> struct vector {
    void push_back(const T& v);
};
}

namespace Renderer {
namespace ShadowMaps {
extern float s_lightViewMatrix[16];
void __cdecl GetFrameStamp(int* out);
struct Partition {
    char pad0[0x6b4];
    std::vector<unsigned> unk6B4;
    void AddSphere(float* center, float radius);
};
}

} // namespace Renderer

// The Object renderable interface is at +4; IBaseObject is at +8.
namespace Graphics {
struct IRenderable {
    virtual void UpdateTransforms();
    virtual Core* vf04();
    virtual void GetAnimatable();
    virtual void GetPlace();
    virtual void GetOrientation();
    virtual void GetBounds();
    virtual void GetWorldBoundingBoxCorners();
    virtual bool GetWorldBoundingSphere(Math::Vector4f* center, float* radius);
};

// Entry in the vector range.
struct IRenderableNode_data {
    unsigned unk4, unk8;
    int stamp;
};
struct IRenderableNode {
    virtual int GetPrimitiveCount();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual bool vf20();
    IRenderableNode_data data;
    int pad10[5];
    unsigned flags;
    void SyncUmbraProperties(unsigned oldFlags);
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

namespace Graphics {

}

namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject {};
}

namespace Umbra {
class Commander {
public:
    virtual ~Commander();
    virtual void command(unsigned);
    int unk4;
};
}
namespace Renderer {
class IPartitionUmbraCommander : public Umbra::Commander {
public:
    virtual ~IPartitionUmbraCommander();
    virtual void command(unsigned int command);
    ShadowMaps::Partition* partition8;
    unsigned unkC;
    unsigned unk10;
    void MarkObjectInPartition(Graphics::IBaseObject* object);
};
}

// FUNCTION: 0x00454BD0
void Renderer::IPartitionUmbraCommander::MarkObjectInPartition(Graphics::IBaseObject* object)
{
    struct {
        Graphics::IRenderableNode** end;
        union {
            Graphics::IRenderableNode** begin;
            unsigned nodeId;
        };
        float radius;
    } bounds;
    Math::Vector4f center;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;

    GraphicsStructures::Object* renderable = static_cast<GraphicsStructures::Object*>(object);

    if (renderable->GetWorldBoundingSphere(&center, &bounds.radius)) {
        bool any = false;
        Core* core = renderable->vf04();
        core->GetVectorRange(&bounds.begin, &bounds.end);
        Graphics::IRenderableNode** it = bounds.begin;
        if (it < bounds.end) {
            do {
                Graphics::IRenderableNode* current = *it;
                Graphics::IRenderableNode_data* mark = &current->data;
                if (!current->vf20() || ((*it)->flags & 0x400) != 0) {
                    ShadowMaps::GetFrameStamp(reinterpret_cast<int*>(mark));
                } else {
                    any = true;
                    if (mark->unk8 != unk10) {
                        mark->unk4 = unkC;
                        mark->unk8 = unk10;
                    } else {
                        mark->unk4 |= unkC;
                    }
                    unsigned objectFlags = object->GetFlags();
                    if ((objectFlags & 0x20) != 0) {
                        Graphics::IRenderableNode* node = *it;
                        unsigned oldFlags = node->flags;
                        node->flags = oldFlags & ~0x10000u;
                        if ((oldFlags & ~0x10000u) != oldFlags) {
                            node->SyncUmbraProperties(oldFlags);
                        }
                    } else {
                        Graphics::IRenderableNode* node = *it;
                        unsigned oldFlags = node->flags;
                        node->flags = oldFlags | 0x10000;
                        if ((oldFlags | 0x10000) != oldFlags) {
                            node->SyncUmbraProperties(oldFlags);
                        }
                        bounds.nodeId = reinterpret_cast<unsigned>(*it);
                        partition8->unk6B4.push_back(bounds.nodeId);
                    }
                    (*it)->data.stamp = -1;
                }
                ++it;
            } while (it < bounds.end);
        }
        if (any) {
            Math::Vector4f in;
            in.x = center.x;
            in.y = center.y;
            in.z = center.z;
            in.w = 1.0f;
            Math::Vector4f outv;
            float* transformed = Math::Matrix4x4f::MultiplyVector4(
                &outv.x, ShadowMaps::s_lightViewMatrix, &in.x);
            center.NormalizedW(transformed);
            partition8->AddSphere(&center.x, bounds.radius);
        }
    }
}
