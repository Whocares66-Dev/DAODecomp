extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x00547AE0 GraphicsStructures::Object::GetTexturedMeshNames. Check: python tools/daocheck.py <this file>

namespace Graphics {
class MaterialObjectInstance {
public:
    bool HasTextureParameters();
};

class IRenderableNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual MaterialObjectInstance* GetMaterialInstance();
    virtual int GetKind();
};
}

namespace GraphicsStructures {
struct MeshName {
    int pad0;
    union {
        wchar_t* heap;
        int inl[4];
    } u;
    int size;
    unsigned int capacity;
};

class ObjectNodeMesh {
public:
    int pad0[0x180 / 4];
    Graphics::IRenderableNode renderableNode;
    MeshName* GetMeshName();
};

struct NodeArray {
    Graphics::IRenderableNode** first;
    Graphics::IRenderableNode** last;
    __forceinline int size() const { unsigned n = 0; if (first) n = last-first; return n; }
    __forceinline Graphics::IRenderableNode*& operator[](unsigned int i) { if (!(i < (unsigned)size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline Graphics::IRenderableNode*& at(unsigned int i);
};

class Object {
public:
    bool GetTexturedMeshNames(wchar_t* out, unsigned int capacity);
private:
    int pad0[0x5c / 4];
    NodeArray renderableNodes;
};
}

namespace PtrVector_AtOrDefault {
extern Graphics::IRenderableNode* s_default;
}

wchar_t* __cdecl wcsncpy(wchar_t* dst, const wchar_t* src, unsigned int count);

__forceinline Graphics::IRenderableNode*& GraphicsStructures::NodeArray::at(unsigned int i)
{
    if (i < (unsigned)size()) return (*this)[i];
    return PtrVector_AtOrDefault::s_default;
}

// FUNCTION: 0x00547AE0
bool GraphicsStructures::Object::GetTexturedMeshNames(wchar_t* out, unsigned int capacity)
{
    unsigned int used = 0;
    unsigned int count;
    if (!renderableNodes.first) count = 0; else count = renderableNodes.last-renderableNodes.first;
    unsigned int i = 0;
    for (; i < count;) {
        {
            Graphics::IRenderableNode** p = &renderableNodes.at(i);
            if ((*p)->GetKind() == 1) {
                Graphics::IRenderableNode* node = renderableNodes.at(i);
                GraphicsStructures::ObjectNodeMesh* mesh = node ? (GraphicsStructures::ObjectNodeMesh*)((char*)node - 0x180) : 0;
                Graphics::MaterialObjectInstance* m = mesh->renderableNode.GetMaterialInstance();
                bool hasTex = m->HasTextureParameters();
                if (hasTex) {
                    GraphicsStructures::MeshName* name = mesh->GetMeshName();
                    unsigned int n = name->size;
                    if (used + n + 1 >= capacity)
                        return false;
                    wcsncpy(out + used, name->capacity >= 8 ? name->u.heap : (wchar_t*)&name->u, n);
                    used += n;
                    out[used] = 0;
                    ++used;
                }
            }
            ++i;
        }
    }
    if (used >= capacity - 1)
        return false;
    out[used] = 0;
    return true;
}
