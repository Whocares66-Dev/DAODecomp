#include <wchar.h>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace Math {

}

namespace Graphics {
class MaterialObjectInstance {
public:
    int HasTextureParameters();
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

namespace ECBase {

}

namespace PtrVector_AtOrDefault {
extern Graphics::IRenderableNode* s_default;
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    T* capacity;

    __forceinline unsigned size() const { if (first == 0) return 0; return last - first; }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T* AtOrDefault(unsigned i) {
        if (i < size()) return &(*this)[i];
        return &PtrVector_AtOrDefault::s_default;
    }
};
}
namespace GraphicsStructures {
class ObjectNodeMesh {
public:
    void OverrideTextures(void* name);
    void SetLightmapOffsetAndScale(const Math::VectorUA4f* vec4);
    ECBase::ECString* GetMeshName();
    int pad0[0x180 / 4];
    Graphics::IRenderableNode renderable;
};

class Object {
public:
    void SetLightmapOnMeshNodes(void* textures, const Math::VectorUA4f* offsetScale, const wchar_t* meshName);
private:
    int pad0[0x58 / 4];
    ECBase::ECDynArray<Graphics::IRenderableNode*> renderableNodes;
};
}

// FUNCTION: 0x00545A90
void GraphicsStructures::Object::SetLightmapOnMeshNodes(void* textures, const Math::VectorUA4f* offsetScale, const wchar_t* meshName)
{
    bool emptyName = wcslen(meshName) == 0;
    unsigned count = renderableNodes.size();
    for (unsigned int i = 0; i < count; ++i) {
        if ((*renderableNodes.AtOrDefault(i))->GetKind() != 1) continue;
        Graphics::IRenderableNode** pn = renderableNodes.AtOrDefault(i);
        ObjectNodeMesh* mesh = (*pn != 0) ? (ObjectNodeMesh*)((char*)*pn - 0x180) : 0;
        unsigned char has = (unsigned char)mesh->renderable.GetMaterialInstance()->HasTextureParameters();
        if (has && emptyName) {
            mesh->OverrideTextures(textures);
            static Math::VectorUA4f s_lightmapOffsetAndScale(0.0f, 0.0f, 1.0f, 1.0f);
            mesh->SetLightmapOffsetAndScale(&s_lightmapOffsetAndScale);
        } else if (has) {
            ECBase::ECString* name = mesh->GetMeshName();
            if (name->operator==(meshName)) {
                mesh->OverrideTextures(textures);
                mesh->SetLightmapOffsetAndScale(offsetScale);
                break;
            }
        }
    }
}
