namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
private:
    int pad[3];
    wchar_t buf[8];
};
}

namespace Math {
class VectorUA4f {
public:
    VectorUA4f(const void* src);
private:
    int v[4];
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeBlueprint();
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
}

namespace Graphics {
class MaterialObjectInstance {
public:
    void SetParameter(void* name, void* value, int byRef);
};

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

namespace GraphicsStructures {
class ObjectNode {
public:
    virtual ~ObjectNode();
    int pad0[(0x150-4)/4];
    Graphics::MaterialObjectInstance* materialInstance;
    int pad1[(0x174-0x154)/4];
    ObjectNodeBlueprint* blueprint;
    int pad178[2];
};
class ObjectNodeMesh : public ObjectNode, public Graphics::IRenderableNode {};
}

namespace PtrVector_AtOrDefault {
extern Graphics::IRenderableNode* s_default;
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

struct NodeVec {
    void* firstIter;
    Graphics::IRenderableNode** first;
    Graphics::IRenderableNode** last;
    Graphics::IRenderableNode** endp;
    __forceinline unsigned int Size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline Graphics::IRenderableNode*& operator[](unsigned int pos) {
        if (!(pos < Size())) _invalid_parameter_noinfo();
        return *(first + pos);
    }
    __forceinline Graphics::IRenderableNode** AtOrDefault(unsigned int index) {
        if (index < Size())
            return &(*this)[index];
        return &PtrVector_AtOrDefault::s_default;
    }
};

namespace GraphicsStructures {
class Object {
public:
    void SetVariationTint(const void* tint);
private:
    int pad0[0x58 / 4];
    NodeVec renderableNodes;
    int pad1[0x264 / 4];
    Math::VectorUA4f variationTint;
};
}

// FUNCTION: 0x00546700
void GraphicsStructures::Object::SetVariationTint(const void* tint)
{
    variationTint.Math::VectorUA4f::VectorUA4f(tint);
    unsigned int count = renderableNodes.Size();
    std::wstring name(L"mml_vUserColorMultiplier");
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
                if (blueprint->GetUseVariationTint()) {
                    Graphics::MaterialObjectInstance* material = mesh->materialInstance;
                    if (material != 0) {
                        material->SetParameter(&name, (void*)&variationTint, 1);
                    }
                }
            }
        }
    }
}
