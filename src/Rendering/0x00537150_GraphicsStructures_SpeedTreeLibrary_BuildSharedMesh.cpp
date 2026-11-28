#include "GraphicsStructures/Mesh.h"
#include <new>
#include "Multithreading/SynchSafePointer.h"
namespace D3DDriver
{
class D3DDevice
{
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
    virtual Graphics::RenderStream *CreateVertexStream(void *, unsigned, int, int, int, int);
};
class D3DGraphicsDriverManager
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual D3DDevice *vf1C();
    static D3DGraphicsDriverManager *Get();
};
} // namespace D3DDriver
namespace Multithreading
{
}
struct VertexBufferBinding
{
    Graphics::RenderStream *buffer;
    unsigned offset;
    unsigned unk8;
    unsigned stride;
    VertexBufferBinding(GraphicsStructures::Mesh *m, unsigned s)
        : buffer(m->deviceBuffer0), offset(0), unk8(0), stride(s)
    {
    }
};
namespace std
{
template <> class vector<VertexBufferBinding>
{
  public:
    vector(unsigned);
    void push_back(const VertexBufferBinding &);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    int pad[4];
};
} // namespace std
namespace GraphicsStructures
{
class SpeedTreeModel;
}
namespace std
{
template <> class vector<GraphicsStructures::SpeedTreeModel *>
{
  public:
    int unk0;
    GraphicsStructures::SpeedTreeModel **first;
    GraphicsStructures::SpeedTreeModel **last;
    int unkC;
    unsigned size() const
    {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    bool empty() const
    {
        return size() == 0;
    }
    GraphicsStructures::SpeedTreeModel **data()
    {
        GraphicsStructures::SpeedTreeModel **p = first;
        if (!empty())
        {
            if (p > last)
                _invalid_parameter_noinfo();
            if (p >= last)
                _invalid_parameter_noinfo();
            return p;
        }
        return 0;
    }
    vector(unsigned);
    void push_back(GraphicsStructures::SpeedTreeModel *const &);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
};
} // namespace std
namespace GraphicsStructures
{
class BillboardLibrary;
class SpeedTreeModel
{
  public:
    int pad0[0x1f0 / 4];
    unsigned geom1f0;
    unsigned unk1F4;
    int pad1[(0x3b0 - 0x1f8) / 4];
    unsigned geom3b0;
    unsigned unk3B4;
    int pad2[(0x570 - 0x3b8) / 4];
    unsigned geom570;
    unsigned unk574;
    int pad3[(0x730 - 0x578) / 4];
    unsigned geom730;
    unsigned unk734;
    int pad4[(0x8f0 - 0x738) / 4];
    unsigned geom8f0;
    unsigned unk8F4;
    bool Compute(int *lightingMethods, int *windMethods);
    void SetEnabled(bool enabled);
    unsigned GetVertexStride(int kind);
    unsigned GetVertexCount(int kind);
    void AppendBillboardTexCoords(BillboardLibrary *library);
    void FillVertexBuffer(void *, int);
    void BuildIndexBuffers(void *, unsigned, unsigned);
    void ReleaseGeometry(unsigned);
};
unsigned SpeedTreeModel::GetVertexCount(int kind)
{
    switch (kind)
    {
    case 1:
        return unk1F4;
    case 2:
        return unk3B4;
    case 4:
        return unk574;
    case 8:
        return unk734;
    case 0x100:
        return unk8F4;
    }
    return 0;
}
unsigned SpeedTreeModel::GetVertexStride(int kind)
{
    switch (kind)
    {
    case 4:
        return geom570;
    case 1:
        return geom1f0;
    case 2:
        return geom3b0;
    case 8:
        return geom730;
    case 0x100:
        return geom8f0;
    }
    return 0;
}
} // namespace GraphicsStructures
class SpeedTree
{
  public:
    void DeleteTransientData(void *treeVector);
};
namespace GraphicsStructures
{
class SpeedTreeLibrary : public SpeedTree
{
  public:
    char pad0[0x1d4];
    Multithreading::SynchSafePointer<Mesh> branchMesh;
    Multithreading::SynchSafePointer<Mesh> frondMesh;
    Multithreading::SynchSafePointer<Mesh> leafCardMesh;
    Multithreading::SynchSafePointer<Mesh> leafMeshMesh;
    std::vector<SpeedTreeModel *> models;
    int pad1[(0x214 - 0x204) / 4];
    unsigned int flags;
    Multithreading::SynchSafePointer<Mesh> BuildSharedMesh(unsigned kind, unsigned vertexCount, unsigned stride,
                                                           std::vector<SpeedTreeModel *> *models);
    bool FinishLoading();
};
} // namespace GraphicsStructures

// The literal converts to a temporary before the mesh is read, as the exe does.
__forceinline void AssignMeshName(GraphicsStructures::Mesh *target, const ECBase::ECString &name)
{
    target->name = name;
}

// FUNCTION: 0x00537150
Multithreading::SynchSafePointer<GraphicsStructures::Mesh> GraphicsStructures::SpeedTreeLibrary::BuildSharedMesh(
    unsigned kind, unsigned vertexCount, unsigned stride, std::vector<SpeedTreeModel *> *models)
{
    using namespace Multithreading;

    if (vertexCount == 0)
    {
        SynchSafePointer<Mesh> empty(0);
        return empty;
    }
    D3DDriver::D3DDevice *driver = D3DDriver::D3DGraphicsDriverManager::Get()->vf1C();
    SynchSafePointer<Mesh> mesh(new Mesh((int)driver));
    void *buffer = operator new(vertexCount * stride);
    unsigned count = models->size();
    SpeedTreeModel **begin = models->data();
    unsigned baseVertex = 0;
    for (unsigned i = 0; i < count; ++i)
    {
        begin[i]->FillVertexBuffer((char *)buffer + baseVertex * stride, kind);
        baseVertex += begin[i]->GetVertexCount(kind);
    }
    mesh.Get()->unk34 = 1;
    mesh.Get()->unk24 = 1;
    mesh.Get()->ownsDeviceBuffers = (int)driver;
    AssignMeshName(mesh.Get(), L"SpeedTreeMesh");
    mesh.Get()->SetDeviceBuffer0(driver->CreateVertexStream(buffer, vertexCount * stride, 2, 1, 0, 0));
    Mesh *targetMesh = mesh.Get();
    const VertexBufferBinding &binding =
        static_cast<const VertexBufferBinding &>(VertexBufferBinding(targetMesh, stride));
    std::vector<VertexBufferBinding> bindings(0U);
    bindings.push_back(binding);
    baseVertex = 0;
    for (unsigned i = 0; i < count; ++i)
    {
        begin[i]->BuildIndexBuffers(&bindings, baseVertex, kind);
        baseVertex += begin[i]->GetVertexCount(kind);
        begin[i]->ReleaseGeometry(kind);
    }
    operator delete(buffer);
    return mesh;
}

// FUNCTION: 0x00537400
bool GraphicsStructures::SpeedTreeLibrary::FinishLoading()
{
    if (flags & 1)
    {
        int wind[3];
        int lighting[3];
        lighting[0] = 0;
        lighting[2] = 0;
        lighting[1] = 0;
        wind[0] = 0;
        wind[2] = 0;
        wind[1] = 0;
        std::vector<SpeedTreeModel *> ids(0);
        unsigned total;
        SpeedTreeModel **it;
        unsigned stride = 0;
        unsigned c1 = 0, c2 = 0, c3 = 0, c4 = 0;
        unsigned s1 = 0, s2 = 0, s3 = 0, s4 = 0;
        total = models.size();
        it = models.data();
        for (unsigned i = 0; i < total; ++i)
        {
            SpeedTreeModel *m = it[i];
            SpeedTreeModel *target = m;
            if (m)
            {
                if (m->Compute(lighting, wind))
                {
                    c1 += m->GetVertexCount(1);
                    c2 += m->GetVertexCount(2);
                    c3 += m->GetVertexCount(4);
                    c4 += m->GetVertexCount(8);
                    if (stride < m->GetVertexStride(1))
                        stride = m->GetVertexStride(1);
                    if (s1 < m->GetVertexStride(2))
                        s1 = m->GetVertexStride(2);
                    if (s2 < m->GetVertexStride(4))
                        s2 = m->GetVertexStride(4);
                    if (s3 < m->GetVertexStride(8))
                        s3 = m->GetVertexStride(8);
                    if (s4 < m->GetVertexStride(0x100))
                        s4 = m->GetVertexStride(0x100);
                    m->AppendBillboardTexCoords(reinterpret_cast<BillboardLibrary *>(this));
                    ids.push_back(target);
                }
                else
                {
                    m->SetEnabled(false);
                }
            }
        }
        branchMesh = BuildSharedMesh(1, c1, stride, &ids);
        frondMesh = BuildSharedMesh(2, c2, s1, &ids);
        leafCardMesh = BuildSharedMesh(4, c3, s2, &ids);
        leafMeshMesh = BuildSharedMesh(8, c4, s3, &ids);
        DeleteTransientData(&ids);
        flags &= ~1u;
    }
    return true;
}
