void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int unk0; T* first; T* last; T* end;
    unsigned size() const { return first == 0 ? 0 : last - first; }
    bool empty() const { return size() == 0; }
    class iterator {
    public:
        T* ptr;
        iterator(T* p) : ptr(p) {}
        iterator(const iterator& other) : ptr(other.ptr) {}
        T& operator*() const { return *ptr; }
    };
    iterator begin() { return iterator(first); }
    T* data() {
        iterator it = begin();
        if (!empty()) {
            if (it.ptr > last) _invalid_parameter_noinfo();
            if (it.ptr >= last) _invalid_parameter_noinfo();
            return &*it;
        } else return 0;
    }
    vector(unsigned n);
    void push_back(const T& v);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}
#include "ResourceHandle.h"
namespace Multithreading {
template<class T> struct SynchSafePointer : ResourceHandle {
    void Release();
    ~SynchSafePointer() { Release(); }
};
}
#include "ResourceHandle.h"
class SpeedTree { public: void DeleteTransientData(void* treeVector); };
namespace GraphicsStructures {
class Mesh;
class BillboardLibrary;
class SpeedTreeModel {
public:
    int pad0[0x1f0 / 4];
    unsigned int geom1f0;
    unsigned int unk1F4;
    int pad1[(0x3b0 - 0x1f8) / 4];
    unsigned int geom3b0;
    unsigned int unk3B4;
    int pad2[(0x570 - 0x3b8) / 4];
    unsigned int geom570;
    unsigned int unk574;
    int pad3[(0x730 - 0x578) / 4];
    unsigned int geom730;
    unsigned int unk734;
    int pad4[(0x8f0 - 0x738) / 4];
    unsigned int geom8f0;
    unsigned int unk8F4;
    bool Compute(int* lightingMethods, int* windMethods);
    void SetEnabled(bool enabled);
    unsigned int GetVertexStride(int kind);
    unsigned int GetVertexCount(int kind);
    void AppendBillboardTexCoords(BillboardLibrary* library);
};
unsigned int SpeedTreeModel::GetVertexStride(int kind)
{
    switch (kind) {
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
unsigned int SpeedTreeModel::GetVertexCount(int kind)
{
    switch (kind) {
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
class SpeedTreeLibrary : public SpeedTree {
public:
    char pad0[0x1d4];
    ResourceHandle branchMesh;
    ResourceHandle frondMesh;
    ResourceHandle leafCardMesh;
    ResourceHandle leafMeshMesh;
    std::vector<SpeedTreeModel*> models;
    int pad1[(0x214 - 0x204)/4];
    unsigned int flags;
    Multithreading::SynchSafePointer<Mesh> BuildSharedMesh(unsigned kind, unsigned count, unsigned stride, std::vector<SpeedTreeModel*>* v);
    bool FinishLoading();
};
}

// FUNCTION: 0x00537400
bool GraphicsStructures::SpeedTreeLibrary::FinishLoading() {
    if (flags & 1) {
        int wind[3];
        int lighting[3];
        lighting[0] = 0; lighting[2] = 0; lighting[1] = 0;
        wind[0] = 0; wind[2] = 0; wind[1] = 0;
        std::vector<SpeedTreeModel*> ids(0);
        unsigned total;
        SpeedTreeModel** it;
        unsigned stride = 0;
        unsigned c1 = 0, c2 = 0, c3 = 0, c4 = 0;
        unsigned s1 = 0, s2 = 0, s3 = 0, s4 = 0;
        total = models.size();
        it = models.data();
        for (unsigned i = 0; i < total; ++i) {
            SpeedTreeModel* m = it[i];
            SpeedTreeModel* target = m;
            if (m) {
                if (m->Compute(lighting, wind)) {
                    c1 += m->GetVertexCount(1);
                    c2 += m->GetVertexCount(2);
                    c3 += m->GetVertexCount(4);
                    c4 += m->GetVertexCount(8);
                    if (stride < m->GetVertexStride(1)) stride = m->GetVertexStride(1);
                    if (s1 < m->GetVertexStride(2)) s1 = m->GetVertexStride(2);
                    if (s2 < m->GetVertexStride(4)) s2 = m->GetVertexStride(4);
                    if (s3 < m->GetVertexStride(8)) s3 = m->GetVertexStride(8);
                    if (s4 < m->GetVertexStride(0x100)) s4 = m->GetVertexStride(0x100);
                    m->AppendBillboardTexCoords(reinterpret_cast<BillboardLibrary*>(this));
                    ids.push_back(target);
                } else {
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
