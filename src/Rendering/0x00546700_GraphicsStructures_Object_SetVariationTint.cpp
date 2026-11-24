#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
// Declare the material setter defined at 0x004F3F40.
#define MaterialObjectInstance() MaterialObjectInstance(); void SetParameter(void*, void*, int)
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#undef MaterialObjectInstance
#include <string>

// This translation unit calls the out-of-line VC8 string constructor and destructor.
namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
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
    virtual void vf18();
    virtual int GetKind();
};
}

namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }

namespace GraphicsStructures {
class ObjectNodeMesh : public ObjectNode, public Graphics::IRenderableNode {};
}

namespace GraphicsStructures {
struct VariationTintDispatch {
    virtual ~VariationTintDispatch();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void Instantiate() = 0;
    virtual void GetNodeSize() = 0;
    virtual int GetTreeSize(int arg);
    virtual int GetFilteredTreeSize();
    virtual void ResolveTargetNode();
    virtual void ApplyMorph(void* morphHandle, const void* weights, char apply);
    virtual void vf20();
    virtual void CollectMaterialNames(void* names);
    virtual unsigned char GetUseVariationTint();
};

struct RenderableNodeArray : ECBase::ECDynArray<Graphics::IRenderableNode*> {
    __forceinline Graphics::IRenderableNode** AtOrDefault(unsigned i) {
        if (i < size()) return &CheckedAt(i);
        return &PtrVector_AtOrDefault::s_default;
    }
};

struct VariationTintObject : Object {
    char padF0[0x2cc - 0xf0];
    Math::VectorUA4f variationTint;
};
}

// FUNCTION: 0x00546700
void GraphicsStructures::Object::SetVariationTint(const void* tint)
{
    Math::VectorUA4f& variationTint = static_cast<VariationTintObject*>(this)->variationTint;
    RenderableNodeArray& renderableNodes = *reinterpret_cast<RenderableNodeArray*>(&pad30[(0x58 - 0x30) / 4]);
    variationTint.Math::VectorUA4f::VectorUA4f(tint);
    unsigned int count = renderableNodes.size();
    ECBase::ECString name(L"mml_vUserColorMultiplier");
    for (unsigned int i = 0; i < count; ++i) {
        Graphics::IRenderableNode* node = *renderableNodes.AtOrDefault(i);
        if (node != 0) {
            ObjectNodeMesh* mesh;
            switch (node->GetKind()) {
            case 1:
            case 6:
            case 7:
                mesh = static_cast<ObjectNodeMesh*>(node);
                break;
            case 0x13:
            case 0x14:
            case 0x15:
                mesh = &static_cast<ObjectNodeMesh&>(*node);
                break;
            default:
                continue;
            }
            if (mesh != 0) {
                ObjectNodeBlueprint* blueprint = mesh->blueprint;
                VariationTintDispatch* dispatch = reinterpret_cast<VariationTintDispatch*>(blueprint);
                if (dispatch->GetUseVariationTint()) {
                    Graphics::MaterialObjectInstance* material = mesh->materialInstance;
                    if (material != 0) {
                        material->SetParameter(&name, &variationTint, 1);
                    }
                }
            }
        }
    }
}
