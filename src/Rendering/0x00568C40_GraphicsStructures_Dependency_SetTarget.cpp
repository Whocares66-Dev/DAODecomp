namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace GraphicsStructures {
class Object {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual int vf10(void* a);
};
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
    void Clear();
    void Detach();
};
}

// FUNCTION: 0x00568C40
void GraphicsStructures::Dependency::SetTarget(void* target)
{
    this->target = (Object*)target;
    if (target != 0) {
        int r = ((Object*)target)->vf10(&this->targetNodeName);
        if (r != 0) {
            this->targetNode = (ObjectNode*)r;
        }
    }
}
