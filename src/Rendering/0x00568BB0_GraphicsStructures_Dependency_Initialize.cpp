namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace GraphicsStructures {
class Object {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84(void* a);
    virtual void vf88(void* a);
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
class ObjectNode;

class Dependency : public Graphics::IMemoryFootprint {
public:
    Object* target;          // +0x4
    ObjectNode* targetNode;  // +0x8
    std::wstring targetNodeName;  // +0xC
    bool appliedThisFrame;   // +0x28

    Dependency();
    virtual ~Dependency();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void RemoveFromFollower(void* a) = 0;
    virtual void SetTarget(void* a);
    virtual void Update(void* a) = 0;
    virtual void vf14();
    virtual void vf18();
    virtual void OnAttached(void* a);
    virtual void OnDetached(void* a);
    void Initialize(void* target, void* node, const std::wstring* nodeName);
};
}

// FUNCTION: 0x00568BB0
void GraphicsStructures::Dependency::Initialize(void* target, void* node, const std::wstring* nodeName)
{
    if (this->target && this->target != (Object*)target)
        this->target->vf88(this);
    if (target)
        ((Object*)target)->vf84(this);
    this->target = (Object*)target;
    this->targetNode = (ObjectNode*)node;
    this->targetNodeName = *nodeName;
}
