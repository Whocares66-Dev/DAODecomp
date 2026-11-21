void __cdecl _invalid_parameter_noinfo();

namespace GraphicsStructures {
class ObjectNode;
}

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* begin_;
    T* end_;
    T* capacity_;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    unsigned size() const { return begin_ == 0 ? 0 : (unsigned)(end_ - begin_); }
    T* data() {
        if (size() == 0) return 0;
        T* p = begin_;
        if (p > end_) _invalid_parameter_noinfo();
        if (p >= end_) _invalid_parameter_noinfo();
        return p;
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool freeMemory);
};
}

namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode() {}
    virtual void GetModelSpaceMatrix() = 0;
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

namespace Graphics {
class MaterialObjectInstance {
public:
    virtual ~MaterialObjectInstance();
};

class GraphicsDriver {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A();
    virtual void DestroyBatch(void* batch);
};

GraphicsDriver* GetSubmitDriver();
}

namespace GraphicsStructures {
class BoundSphere {
public:
    virtual ~BoundSphere();
};
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNode();
    virtual void GetModelSpaceMatrix();
    virtual void GetWorldMatrix(void* outMatrix);
    virtual void SetFaceFXTransform(const float* rotation4, const float* translation4, int unused);
    virtual void GetMemoryFootprint(int* a, int* b);
    ECBase::ECDynArray<ObjectNode*> children;  // +0x10
    int pad1[(0x150 - 0x20) / 4];
    Graphics::MaterialObjectInstance* materialInstance;  // +0x150
    int pad2[(0x164 - 0x154) / 4];
    BoundSphere* boundSphere;  // +0x164
    int pad3;
    void* drawBatch;  // +0x16C
};
}

// FUNCTION: 0x0055EF20
GraphicsStructures::ObjectNode::~ObjectNode()
{
    if (materialInstance != 0) {
        delete materialInstance;
    }
    materialInstance = 0;
    Graphics::GraphicsDriver* driver = Graphics::GetSubmitDriver();
    if (drawBatch != 0) {
        driver->DestroyBatch(drawBatch);
        drawBatch = 0;
    }
    unsigned count = children.size();
    ObjectNode** first = children.data();
    for (unsigned i = 0; i < count; ++i) {
        first[i]->~ObjectNode();
    }
    children.Clear(false);
    if (boundSphere != 0) {
        delete boundSphere;
        boundSphere = 0;
    }
}
