#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
namespace Graphics {
class MaterialObjectInstance {
public:
    int HasTextureParameters();
};
}

namespace Graphics {
class IRenderableNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual Graphics::MaterialObjectInstance* GetMaterialInstance();
    virtual int GetKind();
};

}
namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }
void _invalid_parameter_noinfo();
namespace ECBase {
template<class T> struct ECDynArray {
    int unk0; T* first; T* last; T* capacity;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& operator[](unsigned i) { if (!(i<size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T* AtOrDefault(unsigned i) { if (i<size()) return &(*this)[i]; return &PtrVector_AtOrDefault::s_default; }
};
}
namespace GraphicsStructures {
class ObjectNodeMesh {
public:
    void* GetMeshName();
    void OverrideTextures(void* name);
    void SetLightmapOffsetAndScale(void* vec4);
private:
    int pad0[1];
};

struct LightmapRecord {
    int pad0;
    void* ptr4;
    int pad1[4];
    unsigned int cap;      // +0x18
    int pad2[4];           // +0x1c
    ECBase::ECString name; // +0x2c
};

class Object {
public:
    void ApplyLightmapRecords(std::vector<LightmapRecord>* records);
private:
    int pad0[0x58 / 4];
    ECBase::ECDynArray<Graphics::IRenderableNode*> renderableNodes;
};
}

void _invalid_parameter_noinfo();

template<> bool std::vector<GraphicsStructures::LightmapRecord>::empty() const;

// FUNCTION: 0x00548860
void GraphicsStructures::Object::ApplyLightmapRecords(std::vector<LightmapRecord>* records)
{
    unsigned count;
    Object* owner = this;
    void* meshName;
    unsigned idx;
    if (records->empty())
        return;
    Graphics::IRenderableNode** first = owner->renderableNodes.first;
    count = (first == 0) ? 0 : (((int)owner->renderableNodes.last - (int)first) >> 2);
    idx = 0;
    if (idx < count) {
        do {
            Graphics::IRenderableNode* node = *owner->renderableNodes.AtOrDefault(idx);
            if (node->GetKind() == 1) {
                ObjectNodeMesh* mesh = (ObjectNodeMesh*)((char*)node - 0x180);
                if (((Graphics::IRenderableNode*)((char*)mesh + 0x180))->GetMaterialInstance()->HasTextureParameters() & 0xff) {
                    meshName = mesh->GetMeshName();
                    std::vector<LightmapRecord>::iterator cur = records->begin();

                    bool found = false;
                    for (;;) {
                        std::vector<LightmapRecord>::iterator end = records->end();

                        if (cur == end)
                            break;

                        if (cur->name == *(ECBase::ECString*)meshName) {
                            found = true;
                            break;
                        }

                        ++cur;
                    }
                    if (found) {
                        void* tex;
                        if (cur._Myptr->cap >= 8)
                            tex = cur._Myptr->ptr4;
                        else
                            tex = (void*)((char*)cur._Myptr + 4);
                        mesh->OverrideTextures(tex);
                        mesh->SetLightmapOffsetAndScale((char*)cur._Myptr + 0x1c);
                    }
                }
            }
            ++idx;
        } while (idx < count);
    }
}





