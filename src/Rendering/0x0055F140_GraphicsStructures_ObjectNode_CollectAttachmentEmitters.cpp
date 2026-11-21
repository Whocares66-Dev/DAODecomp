extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace std {
template<class T> struct vector {
    int allocator;
    T* first;
    T* last;
    T* limit;
    // Visible body proves that push_back does not retain the argument reference.
    __declspec(noinline) void push_back(const T& v) { if (last != limit) *last++ = v; }
};
}

namespace ECBase {
template<class T> struct ECDynArray {
    static T s_default;
    int allocator;
    T* first;
    T* last;
    T* limit;
    __forceinline unsigned Size() const { if (!first) return 0; return unsigned(last-first); }
    __forceinline T& at(unsigned i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    __forceinline T& operator[](unsigned i) {
        if (i < Size()) return at(i);
        return s_default;
    }
};
}

namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode() {}
    virtual void GetModelSpaceMatrix() = 0;
    virtual void GetWorldTranslation(float* pos4) = 0;
    virtual void GetWorldRotation(float* quat4) = 0;
    virtual void UpdateAndGetWorldTranslation(float* pos4) = 0;
    virtual void UpdateAndGetWorldRotation(float* quat4) = 0;
    virtual void EnsureTransformsUpdated() = 0;
    virtual void GetVertexStreamMask() = 0;
    virtual void GetLocalTranslation() = 0;
    virtual void GetBindMatrices(float* bind16, float* inverseBind16) = 0;
    virtual void* GetName() = 0;
    virtual void vf2C();
    virtual void vf30();
};
}

namespace GraphicsStructures {
struct ObjectNodeEmitterBlueprint {
    char pad0[0x130];
    unsigned char flags130;
};
}

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode {
public:
    virtual ~ObjectNode();
    virtual void GetModelSpaceMatrix();
    virtual void GetWorldTranslation(float* pos4);
    virtual void GetWorldRotation(float* quat4);
    virtual void UpdateAndGetWorldTranslation(float* pos4);
    virtual void UpdateAndGetWorldRotation(float* quat4);
    virtual void EnsureTransformsUpdated();
    virtual void GetVertexStreamMask();
    virtual void GetLocalTranslation();
    virtual void GetBindMatrices(float* bind16, float* inverseBind16);
    virtual void* GetName();
    virtual void vf2C();
    virtual void vf30();
    virtual int GetKind();
    char pad1[0x10 - 0x4];
    ECBase::ECDynArray<ObjectNode*> children;
    void CollectAttachmentEmitters(std::vector<ObjectNode*>* outNodes);
};
class ObjectNodeEmitter : public ObjectNode {
public:
    char pad2[0x310 - 0x20];
    ObjectNodeEmitterBlueprint* emitterBlueprint; // +0x310
};
}

// FUNCTION: 0x0055F140
void GraphicsStructures::ObjectNode::CollectAttachmentEmitters(std::vector<ObjectNode*>* outNodes)
{
    for (unsigned i=0; i<children.Size(); ++i) {
        ObjectNode* node = children[i];
        int kind = node->GetKind();
        if ((kind == 6 || kind == 7 || kind == 0x13 || kind == 0x14) &&
            (static_cast<ObjectNodeEmitter*>(node)->emitterBlueprint->flags130 & 2) != 0) {
            outNodes->push_back(node);
        }
        node->CollectAttachmentEmitters(outNodes);
    }
}
