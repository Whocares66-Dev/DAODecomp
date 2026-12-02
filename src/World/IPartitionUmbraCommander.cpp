#include "Math/Vector4f.h"
#include "Renderer/IPartitionUmbraCommander.h"
// These legacy headers each declare their own vector facade.
#include "Math/Sphere.h"
#include "Math/Matrix4x4f.h"
__forceinline Math::Sphere::~Sphere()
{
}
#include "GraphicsStructures/Object.h"
#include "Graphics/IRenderable.h" // verified class header (tools/adopt.py)

// out of line in the exe (the library: std::vector<unsigned int>::push_back)
template <> void std::vector<unsigned int>::push_back(const unsigned int &);
// not <new>'s placement operator (throw()): the original's construction is
// under exception handling
inline void *operator new(unsigned int, void *p, int)
{
    return p;
}
// Word storage avoids treating the header's opaque character padding as a
// buffer.
template <class T> struct __declspec(align(16)) InPlace
{
    unsigned words[sizeof(T) / sizeof(unsigned)];
    __forceinline InPlace()
    {
        new (words, 0) T;
    }
    __forceinline ~InPlace()
    {
        ((T *)words)->T::~T();
    }
    __forceinline T &get()
    {
        return *(T *)words;
    }
};

extern Renderer::IPartitionUmbraCommander *g_pIPartitionUmbraCommander;

struct RenderNodeRange
{
    template <class T> void GetVectorRange(T **outBegin, T **outEnd);
};

namespace Renderer
{
namespace ShadowMaps
{
extern float s_lightViewMatrix[16];
}
} // namespace Renderer

namespace Renderer
{
namespace ShadowMaps
{
void __cdecl GetFrameStamp(int *out);
}
} // namespace Renderer


extern "C" void _ReadWriteBarrier();

namespace Renderer
{
class IUmbraRenderer;
}
extern Renderer::IUmbraRenderer *g_pUmbraRenderer;

extern "C" size_t mbstowcs(wchar_t *dst, const char *src, size_t n);

#include <stddef.h>
namespace
{
typedef Renderer::IPartitionUmbraCommander StdLayoutClass0;
typedef char StdOffset0_partition[offsetof(StdLayoutClass0, partition) == 0x8 ? 1 : -1];
typedef char StdOffset0_partitionMask[offsetof(StdLayoutClass0, partitionMask) == 0xC ? 1 : -1];
typedef char StdOffset0_frameStamp[offsetof(StdLayoutClass0, frameStamp) == 0x10 ? 1 : -1];
} // namespace

// From
// src/World/0x00452E10_Renderer_IPartitionUmbraCommander_EnsureInstance.cpp
// FUNCTION: 0x00452E10
void Renderer::IPartitionUmbraCommander::EnsureInstance()
{
    if (g_pIPartitionUmbraCommander == 0)
    {
        g_pIPartitionUmbraCommander = new IPartitionUmbraCommander();
    }
}

// From
// src/World/0x00454BD0_Renderer_IPartitionUmbraCommander_MarkObjectInPartition.cpp
// FUNCTION: 0x00454BD0
void Renderer::IPartitionUmbraCommander::MarkObjectInPartition(Graphics::IBaseObject *object)
{
    struct
    {
        Graphics::IRenderableNode **end;
        union {
            Graphics::IRenderableNode **begin;
            unsigned nodeId;
        };
        float radius;
    } bounds;
    __declspec(align(16)) Math::Vector4f center;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;

    GraphicsStructures::Object *renderable = static_cast<GraphicsStructures::Object *>(object);

    // The verified interface leaves these virtual signatures opaque.
    Graphics::IRenderable *iface = reinterpret_cast<Graphics::IRenderable *>(reinterpret_cast<char *>(renderable) + 4);
    if (((bool(__thiscall *)(Graphics::IRenderable *, Math::Vector4f *, float *))(*(void ***)iface)[7])(iface, &center,
                                                                                                        &bounds.radius))
    {
        bool any = false;
        RenderNodeRange *core = ((RenderNodeRange * (__thiscall *)(Graphics::IRenderable *))(*(void ***)iface)[1])(iface);
        core->GetVectorRange(&bounds.begin, &bounds.end);
        Graphics::IRenderableNode **it = bounds.begin;
        if (it < bounds.end)
        {
            do
            {
                Graphics::IRenderableNode *current = *it;
                Graphics::IRenderableNode_data *mark =
                    reinterpret_cast<Graphics::IRenderableNode_data *>(&current->data);
                if (!current->slot08() || ((*it)->flags & 0x400) != 0)
                {
                    ShadowMaps::GetFrameStamp(reinterpret_cast<int *>(mark));
                }
                else
                {
                    any = true;
                    if (mark->frameStamp != frameStamp)
                    {
                        mark->partitionMask = partitionMask;
                        mark->frameStamp = frameStamp;
                    }
                    else
                    {
                        mark->partitionMask |= partitionMask;
                    }
                    unsigned objectFlags = object->GetFlags();
                    if ((objectFlags & 0x20) != 0)
                    {
                        Graphics::IRenderableNode *node = *it;
                        unsigned oldFlags = node->flags;
                        node->flags = oldFlags & ~0x10000u;
                        if ((oldFlags & ~0x10000u) != oldFlags)
                        {
                            node->SyncUmbraProperties(oldFlags);
                        }
                    }
                    else
                    {
                        Graphics::IRenderableNode *node = *it;
                        unsigned oldFlags = node->flags;
                        node->flags = oldFlags | 0x10000;
                        if ((oldFlags | 0x10000) != oldFlags)
                        {
                            node->SyncUmbraProperties(oldFlags);
                        }
                        bounds.nodeId = reinterpret_cast<unsigned>(*it);
                        partition->invisibleCasters.push_back(bounds.nodeId);
                    }
                    (*it)->stamp = -1;
                }
                ++it;
            } while (it < bounds.end);
        }
        if (any)
        {
            __declspec(align(16)) Math::Vector4f in;
            in.x = center.x;
            in.y = center.y;
            in.z = center.z;
            in.w = 1.0f;
            __declspec(align(16)) Math::Vector4f outv;
            float *transformed = ((float *(__cdecl *)(float *, float *, float *))Math::Matrix4x4f::MultiplyVector4)(
                &outv.x, ShadowMaps::s_lightViewMatrix, &in.x);
            center.NormalizedW(transformed);
            partition->AddSphere(&center.x, bounds.radius);
        }
    }
}

// From
// src/World/0x00454D70_Renderer_IPartitionUmbraCommander_MarkNodeInPartition.cpp
// FUNCTION: 0x00454D70
void Renderer::IPartitionUmbraCommander::MarkNodeInPartition(Graphics::IRenderableNode *node,
                                                             Graphics::IBaseObject *bounds)
{
    Math::Vector4f v;
    Math::Vector4f vs;
    Math::Vector4f out;
    InPlace<Math::Sphere> sphereStorage;
    Math::Sphere &sphere = sphereStorage.get();
    Graphics::IRenderableNode *n = node;

    Graphics::IRenderableNode_data *data = reinterpret_cast<Graphics::IRenderableNode_data *>(&n->data);
    if (n->GetWorldBoundingSphere(&sphere))
    {
        if (!(n->flags & 0x400))
        {
            if (n->slot08())
            {
                if (data->frameStamp != this->frameStamp)
                {
                    data->partitionMask = this->partitionMask;
                    data->frameStamp = this->frameStamp;
                }
                else
                {
                    data->partitionMask |= this->partitionMask;
                }
                vs.x = 0.0f;
                vs.y = 0.0f;
                vs.z = 0.0f;
                v.x = sphere.center.x;
                v.y = sphere.center.y;
                v.z = sphere.center.z;
                v.w = 1.0f;
                vs.NormalizedW(((float *(__cdecl *)(float *, float *, float *))Math::Matrix4x4f::MultiplyVector4)(
                    (float *)&out, ShadowMaps::s_lightViewMatrix, (float *)&v));
                partition->AddSphere((float *)&vs, sphere.radius);
                unsigned int b = bounds->GetFlags();
                unsigned int flags = n->flags;
                if (b & 0x20)
                {
                    n->flags = flags & 0xfffeffff;
                    if ((flags & 0xfffeffff) != flags)
                    {
                        n->SyncUmbraProperties(flags);
                        n->stamp = -1;
                        return;
                    }
                }
                else
                {
                    n->flags = flags | 0x10000;
                    if ((flags | 0x10000) != flags)
                    {
                        n->SyncUmbraProperties(flags);
                    }
                    unsigned int id = (unsigned int)node;
                    partition->invisibleCasters.push_back(id);
                }
                n->stamp = -1;
            }
            else
            {
                ShadowMaps::GetFrameStamp((int *)&data->partitionMask);
            }
        }
        else
        {
            ShadowMaps::GetFrameStamp((int *)&data->partitionMask);
        }
    }
    else
    {
        ShadowMaps::GetFrameStamp((int *)&data->partitionMask);
    }
}

// From src/World/0x004552A0_Renderer_IPartitionUmbraCommander_command.cpp
// FUNCTION: 0x004552A0
void Renderer::IPartitionUmbraCommander::command(unsigned int command)
{
    Umbra::Commander *cmd = this;
    switch (command)
    {
    case 0x30: {
        const Umbra::Commander::Instance *inst = getInstance();
        UserPointer *up = static_cast<UserPointer *>(inst->getUserPointer());
        if (up->object != 0)
        {
            unsigned flags = up->object->GetFlags();
            _ReadWriteBarrier();
            if ((flags & 0x100) != 0)
            {
                Graphics::IBaseObject *o1 = up->object;
                MarkObjectInPartition(o1);
                return;
            }
        }
        if (up->node != 0)
        {
            char *p = reinterpret_cast<char *>(up->node->GetOwnerRenderable());
            if (p != 0)
            {
                char *o = p - 4;
                if (o != 0)
                {
                    Graphics::IBaseObject *bounds = (Graphics::IBaseObject *)(o + 8);
                    unsigned flags = bounds->GetFlags();
                    if ((flags & 0x10000) != 0)
                    {
                        MarkNodeInPartition(up->node, bounds);
                    }
                }
            }
        }
        return;
    }
    case 0x60: {
        const char *src = getTextMessage();
        wchar_t buf[254];
        mbstowcs(buf, src, 0xff);
        return;
    }
    case 0x62: {
        Vector3f pts[2];
        Vector4 v4;
        v4.x = 0.0f;
        v4.y = 0.0f;
        v4.z = 0.0f;
        v4.w = 0.0f;
        getLine3D(*reinterpret_cast<Umbra::Vector3 *>(pts), *reinterpret_cast<Umbra::Vector3 *>(pts + 1),
                  *reinterpret_cast<Umbra::Vector4 *>(&v4));
        void *r = (void *)g_pUmbraRenderer;
        void **vt = *(void ***)r;
        ((void(__thiscall *)(void *, Vector3f *, Vector3f *, Vector4 *))vt[10])(r, pts, pts + 1, &v4);
        return;
    }
    }
}
