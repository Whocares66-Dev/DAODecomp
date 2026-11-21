extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0; T* first; T* last; T* capacity;
    __forceinline unsigned size() const { return first == 0 ? 0 : last-first; }
    __forceinline T& at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first+i);
    }
};
}
namespace ECBase {
class ECString {
public:
    int pad0[5];
    unsigned unk14;
    bool EqualsNoCase(ECString* other);
};
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return std::vector<T>::at(i);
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
    virtual ECBase::ECString* GetName() = 0;
};
}

namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode() {}
    virtual void GetWorldMatrix(void* outMatrix) = 0;
};
}

namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode() {}
    virtual void SetFaceFXTransform(const float* rotation4, const float* translation4, int unused) = 0;
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    ObjectNode* FindNodeByName(const ECBase::ECString* name);
    ECBase::ECDynArray<ObjectNode*> children;
};
}

// FUNCTION: 0x0055E280
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNode::FindNodeByName(const ECBase::ECString* name)
{
    if (name->unk14 == 0) {
        return 0;
    }
    if (GetName()->EqualsNoCase((ECBase::ECString*)name)) {
        return this;
    }
    unsigned count;
    if (children.first == 0) {
        count = 0;
    } else {
        count = children.last - children.first;
    }
    unsigned i = 0;
    if (count > 0) {
        do {
            ObjectNode* r = children[i]->FindNodeByName(name);
            if (r != 0) {
                return r;
            }
            ++i;
        } while (i < count);
    }
    return 0;
}
