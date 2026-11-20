namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& s);
};
}

namespace ECBase {
class ECString {
public:
    int pad[7];
    bool operator!=(ECString* other);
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
    virtual void vf18();
    virtual int GetKind();
};
}

namespace PtrVector_AtOrDefault {
extern Graphics::IRenderableNode* s_default;
}

extern "C" void __cdecl _invalid_parameter_noinfo();
struct NodeVec {
    Graphics::IRenderableNode** first;
    Graphics::IRenderableNode** last;
    __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline Graphics::IRenderableNode*& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline Graphics::IRenderableNode** At(unsigned i) {
        if (i < size()) return &(*this)[i];
        return &PtrVector_AtOrDefault::s_default;
    }
};
namespace GraphicsStructures {
class ObjectNodeMesh {
public:
    void ApplyTextureVariant();
};

class Object {
public:
    void SetTextureVariant(ECBase::ECString* variantName);
    __forceinline Graphics::IRenderableNode** ElementOrDefault(int i) {
        return nodes.At(i);
    }
private:
    int pad0[0x5C / 4];
    NodeVec nodes;
    int pad1[(0x158 - 0x64) / 4];
    std::wstring textureVariant;
};
}

// FUNCTION: 0x005459E0
void GraphicsStructures::Object::SetTextureVariant(ECBase::ECString* variantName)
{
    if (((ECBase::ECString*)&textureVariant)->operator!=(variantName)) {
        textureVariant = *(const std::wstring*)variantName;
        int count;
        if (nodes.first == 0) {
            count = 0;
        } else {
            count = ((int)nodes.last - (int)nodes.first) >> 2;
        }
        for (int i = 0; i < count; ++i) {
            Graphics::IRenderableNode* node = *ElementOrDefault(i);
            if (node->GetKind() == 1) {
                Graphics::IRenderableNode* n2 = *ElementOrDefault(i);
                ObjectNodeMesh* mesh = n2 != 0 ? (ObjectNodeMesh*)((char*)n2 - 0x180) : 0;
                mesh->ApplyTextureVariant();
            }
        }
    }
}
